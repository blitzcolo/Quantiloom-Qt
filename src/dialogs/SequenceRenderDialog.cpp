/**
 * @file SequenceRenderDialog.cpp
 * @brief Sequence render implementation
 */

#include "SequenceRenderDialog.hpp"

#include "OfflineExport.hpp"
#include "../ui/UiStyle.hpp"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QFileDialog>
#include <QFileInfo>
#include <QFile>
#include <QDir>
#include <QThread>
#include <QPointer>
#include <QMessageBox>
#include <QTextStream>
#include <QStandardItemModel>
#include <QDialogButtonBox>
#include <QEvent>

#include <core/Config.hpp>
#include <core/Image.hpp>
#include <io/ImageIO.hpp>
#include <postprocess/CameraConfigIO.hpp>
#include <postprocess/PreviewTonemap.hpp>
#include <renderer/OfflineRenderer.hpp>
#include <dataset/ExportSession.hpp>
#include <renderer/RenderDevice.hpp>

#include <algorithm>
#include <exception>
#include <limits>
#include <optional>
#include <utility>

SequenceRenderDialog::SequenceRenderDialog(const SceneConfig& config,
                                           QStringList materialNames,
                                           const quantiloom::TimelineInfo& timeline, QWidget* parent)
    : QDialog(parent)
    , m_baseConfig(config)
    , m_materialNames(std::move(materialNames))
    , m_timeline(timeline)
{
    setupUi();
    updatePreview();
}

SequenceRenderDialog::~SequenceRenderDialog() {
    // Same contract as the cube export: the worker owns nothing this dialog
    // outlives. It reaches the dialog only through its QPointer, and reads the
    // cancel flag through the share of it it captured rather than through
    // `this`, so waiting here is about the GPU work and nothing else.
    if (m_worker && m_worker->isRunning()) {
        m_cancelled->store(true);
        m_worker->wait();
    }
}

void SequenceRenderDialog::setupUi() {
    setMinimumWidth(560);
    m_styling.attach(this);

    // Every caption is created empty and filled by retranslateUi(), so a
    // language switch while the dialog is open re-words all of it.
    const auto caption = [this](const char* text) {
        auto* label = new QLabel(this);
        m_captions.push_back({label, text});
        return label;
    };

    auto* mainLayout = new QVBoxLayout(this);

    m_introLabel = new QLabel(this);
    m_introLabel->setWordWrap(true);
    m_styling.bind([this] { uistyle::applyHintStyle(m_introLabel); });
    mainLayout->addWidget(m_introLabel);

    // ------------------------------------------------------------------
    // Which of the two things varies
    // ------------------------------------------------------------------
    auto* modeRow = new QFormLayout();
    m_modeCombo = new QComboBox(this);
    m_modeCombo->setObjectName(QStringLiteral("sequenceMode"));
    m_modeCombo->addItem(QString());   // material temperature sweep
    m_modeCombo->addItem(QString());   // timeline
    if (!m_timeline.present) {
        // Offered but not selectable: saying the mode exists and why it is
        // unavailable beats leaving a user to wonder where it went.
        auto* model = qobject_cast<QStandardItemModel*>(m_modeCombo->model());
        if (model != nullptr && model->item(1) != nullptr) {
            model->item(1)->setEnabled(false);
        }
    }
    connect(m_modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { onModeChanged(); });
    modeRow->addRow(caption(QT_TR_NOOP("Vary:")), m_modeCombo);
    mainLayout->addLayout(modeRow);

    // ------------------------------------------------------------------
    // What varies
    // ------------------------------------------------------------------
    auto* sweepGroup = new QGroupBox(this);
    m_sweepPage = sweepGroup;
    auto* sweepLayout = new QFormLayout(sweepGroup);

    m_materialCombo = new QComboBox();
    m_materialCombo->setObjectName(QStringLiteral("sequenceMaterial"));
    m_materialCombo->addItems(m_materialNames);
    connect(m_materialCombo, &QComboBox::currentTextChanged,
            this, &SequenceRenderDialog::onSweepChanged);
    sweepLayout->addRow(caption(QT_TR_NOOP("Material:")), m_materialCombo);

    m_startTemp = new QDoubleSpinBox();
    m_startTemp->setObjectName(QStringLiteral("sequenceStartTemperature"));
    m_startTemp->setRange(1.0, 2000.0);
    m_startTemp->setDecimals(1);
    m_startTemp->setSingleStep(5.0);
    m_startTemp->setSuffix(QStringLiteral(" K"));
    m_startTemp->setValue(280.0);
    connect(m_startTemp, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SequenceRenderDialog::onSweepChanged);
    sweepLayout->addRow(caption(QT_TR_NOOP("From:")), m_startTemp);

    m_endTemp = new QDoubleSpinBox();
    m_endTemp->setObjectName(QStringLiteral("sequenceEndTemperature"));
    m_endTemp->setRange(1.0, 2000.0);
    m_endTemp->setDecimals(1);
    m_endTemp->setSingleStep(5.0);
    m_endTemp->setSuffix(QStringLiteral(" K"));
    m_endTemp->setValue(340.0);
    connect(m_endTemp, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SequenceRenderDialog::onSweepChanged);
    sweepLayout->addRow(caption(QT_TR_NOOP("To:")), m_endTemp);

    m_frameCount = new QSpinBox();
    m_frameCount->setObjectName(QStringLiteral("sequenceFrameCount"));
    m_frameCount->setRange(1, 999);
    m_frameCount->setValue(5);
    connect(m_frameCount, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SequenceRenderDialog::onSweepChanged);
    sweepLayout->addRow(caption(QT_TR_NOOP("Frames:")), m_frameCount);

    mainLayout->addWidget(sweepGroup);

    // ------------------------------------------------------------------
    // ...or which ticks
    // ------------------------------------------------------------------
    auto* timelineGroup = new QGroupBox(this);
    m_timelinePage = timelineGroup;
    auto* timelineLayout = new QFormLayout(timelineGroup);

    const int lastTick =
        m_timeline.present ? static_cast<int>(std::max<long long>(m_timeline.TickCount() - 1, 0))
                           : 0;

    m_fromTick = new QSpinBox();
    m_fromTick->setObjectName(QStringLiteral("sequenceFromTick"));
    m_fromTick->setRange(0, lastTick);
    m_fromTick->setValue(0);
    connect(m_fromTick, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SequenceRenderDialog::onSweepChanged);
    timelineLayout->addRow(caption(QT_TR_NOOP("From tick:")), m_fromTick);

    m_toTick = new QSpinBox();
    m_toTick->setObjectName(QStringLiteral("sequenceToTick"));
    m_toTick->setRange(0, lastTick);
    m_toTick->setValue(lastTick);
    connect(m_toTick, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SequenceRenderDialog::onSweepChanged);
    timelineLayout->addRow(caption(QT_TR_NOOP("To tick:")), m_toTick);

    m_everyTick = new QSpinBox();
    m_everyTick->setObjectName(QStringLiteral("sequenceEveryTick"));
    m_everyTick->setRange(1, 10000);
    m_everyTick->setValue(1);
    connect(m_everyTick, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SequenceRenderDialog::onSweepChanged);
    timelineLayout->addRow(caption(QT_TR_NOOP("Every:")), m_everyTick);

    timelineGroup->setVisible(false);
    mainLayout->addWidget(timelineGroup);

    // ------------------------------------------------------------------
    // Where it goes, and at what quality
    // ------------------------------------------------------------------
    auto* outputGroup = new QGroupBox(this);
    m_outputGroup = outputGroup;
    auto* outputLayout = new QFormLayout(outputGroup);

    // Here rather than under Sweep: both modes trace every frame to this
    // count, and the Sweep group is hidden in Timeline mode.
    m_spp = new QSpinBox();
    m_spp->setObjectName(QStringLiteral("sequenceSpp"));
    m_spp->setRange(1, 100000);
    // A document set to infinite accumulation (0) has no count to carry over,
    // and every frame has to finish; 16 is the cube export's answer too.
    m_spp->setValue(static_cast<int>(m_baseConfig.spp > 0 ? m_baseConfig.spp : 16));
    connect(m_spp, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SequenceRenderDialog::onSweepChanged);
    outputLayout->addRow(caption(QT_TR_NOOP("Samples per frame:")), m_spp);

    auto* dirRow = new QHBoxLayout();
    m_outputDirEdit = new QLineEdit(m_baseConfig.baseDir);
    m_outputDirEdit->setObjectName(QStringLiteral("sequenceOutputDir"));
    m_browseButton = new QPushButton();
    connect(m_browseButton, &QPushButton::clicked,
            this, &SequenceRenderDialog::onBrowseOutputDir);
    dirRow->addWidget(m_outputDirEdit, 1);
    dirRow->addWidget(m_browseButton);
    outputLayout->addRow(caption(QT_TR_NOOP("Directory:")), dirRow);

    m_nameTemplateEdit = new QLineEdit(QStringLiteral("frame_{index}_{temperature}K.exr"));
    m_nameTemplateEdit->setObjectName(QStringLiteral("sequenceNameTemplate"));
    connect(m_nameTemplateEdit, &QLineEdit::textChanged,
            this, &SequenceRenderDialog::onSweepChanged);
    outputLayout->addRow(caption(QT_TR_NOOP("Name:")), m_nameTemplateEdit);

    mainLayout->addWidget(outputGroup);

    // ------------------------------------------------------------------
    // What that comes to
    // ------------------------------------------------------------------
    // Shown rather than described: a sweep is easy to get wrong by one frame
    // or one kelvin, and the list says exactly what will be written.
    m_previewEdit = new QPlainTextEdit(this);
    m_previewEdit->setReadOnly(true);
    m_previewEdit->setMaximumHeight(140);
    mainLayout->addWidget(m_previewEdit);

    m_statusLabel = new QLabel(this);
    m_statusLabel->setWordWrap(true);
    m_styling.bind([this] { uistyle::applyHintStyle(m_statusLabel); });
    mainLayout->addWidget(m_statusLabel);

    m_progress = new QProgressBar(this);
    m_progress->setRange(0, 100);
    m_progress->setVisible(false);
    mainLayout->addWidget(m_progress);

    auto* buttons = new QDialogButtonBox(this);
    m_manifestButton = buttons->addButton(QString(), QDialogButtonBox::ActionRole);
    connect(m_manifestButton, &QPushButton::clicked,
            this, &SequenceRenderDialog::onExportManifest);
    m_startButton = buttons->addButton(QString(), QDialogButtonBox::AcceptRole);
    m_startButton->setObjectName(QStringLiteral("sequenceStart"));
    m_startButton->setDefault(true);
    // Not the box's accepted(): Render starts a run and leaves the dialog open.
    connect(m_startButton, &QPushButton::clicked, this, &SequenceRenderDialog::onStartOrCancel);
    m_closeButton = buttons->addButton(QDialogButtonBox::Close);
    connect(m_closeButton, &QPushButton::clicked, this, &QDialog::reject);
    mainLayout->addWidget(buttons);

    retranslateUi();
}

void SequenceRenderDialog::retranslateUi() {
    setWindowTitle(tr("Render Sequence"));
    for (const Caption& c : m_captions) {
        c.label->setText(tr(c.text));
    }
    m_modeCombo->setItemText(0, tr("Material temperature sweep"));
    m_modeCombo->setItemText(1, tr("Timeline"));
    m_modeCombo->setToolTip(
        m_timeline.present
            ? QString()
            : tr("This document declares no [timeline], so there are no ticks to "
                 "render."));
    m_sweepPage->setTitle(tr("Sweep"));
    m_timelinePage->setTitle(tr("Timeline"));
    m_outputGroup->setTitle(tr("Output"));
    m_everyTick->setToolTip(
        tr("Render every Nth scene tick. Thermal motion follows scene time; "
           "camera acquisitions follow the device frame period independently."));
    m_spp->setToolTip(tr("Samples per frame. Every frame is traced to completion, "
                         "so this multiplies by the frame count."));
    m_browseButton->setText(tr("Browse..."));
    m_manifestButton->setText(tr("Export Manifest..."));
    m_manifestButton->setToolTip(
        tr("Write this sequence as a batch manifest the command line renders, "
           "for a run long enough to want a machine of its own. The manifest "
           "names a configuration file on disk, so edits not yet saved are not "
           "in it."));
    m_startButton->setText(m_running ? tr("Stop") : tr("Render"));
    m_closeButton->setText(tr("Close"));
    updateModeText();
    updatePreview();
}

void SequenceRenderDialog::updateModeText() {
    if (mode() == Mode::Timeline) {
        m_introLabel->setText(
            tr("One scene, one frame per tick. The clock moves between frames; "
               "everything else is the document as it stands."));
        m_nameTemplateEdit->setToolTip(
            tr("{tick} is the scene tick, zero padded; {time_s} is its time in "
               "seconds; {index} is the frame number."));
    } else {
        m_introLabel->setText(
            tr("One scene, one frame per step. Each frame overrides a material's "
               "temperature and its own output file; everything else is the "
               "document as it stands."));
        m_nameTemplateEdit->setToolTip(
            tr("{index} is the frame number, zero padded; {temperature} is its "
               "temperature in kelvin, rounded."));
    }
}

void SequenceRenderDialog::changeEvent(QEvent* event) {
    QDialog::changeEvent(event);
    if (event->type() == QEvent::LanguageChange) {
        retranslateUi();
    }
}

void SequenceRenderDialog::reject() {
    if (m_running) {
        // Closing is a request to stop, honoured between frames like the Stop
        // button; the dialog goes when the frame in flight is written. Closing
        // outright would destroy it with the worker still tracing, and the
        // destructor would block the window until that frame finished.
        m_cancelled->store(true);
        m_closeWhenStopped = true;
        m_startButton->setEnabled(false);
        m_statusLabel->setText(tr("Stopping after this frame, then closing..."));
        return;
    }
    QDialog::reject();
}

void SequenceRenderDialog::setInputsEnabled(const bool enabled) {
    // A run reads the inputs when it starts; editing them afterwards would
    // rewrite the preview and the status line under a render that is not
    // going to follow them.
    m_modeCombo->setEnabled(enabled);
    m_sweepPage->setEnabled(enabled);
    m_timelinePage->setEnabled(enabled);
    m_outputGroup->setEnabled(enabled);
    m_manifestButton->setEnabled(enabled);
}

double SequenceRenderDialog::frameTemperature(const int index) const {
    const int frames = m_frameCount->value();
    if (frames <= 1) {
        return m_startTemp->value();
    }
    const double t = static_cast<double>(index) / static_cast<double>(frames - 1);
    return m_startTemp->value() + t * (m_endTemp->value() - m_startTemp->value());
}

QString SequenceRenderDialog::frameOutputName(const int index) const {
    // Zero padded to the width of the last index, so the files sort in the
    // order they were rendered in every file browser there is.
    const int width = QString::number(m_frameCount->value()).size();
    QString name = m_nameTemplateEdit->text();
    if (name.isEmpty()) {
        name = QStringLiteral("frame_{index}.exr");
    }
    name.replace(QStringLiteral("{index}"),
                 QString::number(index + 1).rightJustified(width, QLatin1Char('0')));
    name.replace(QStringLiteral("{temperature}"),
                 QString::number(qRound(frameTemperature(index))));
    return name;
}

SequenceRenderDialog::Mode SequenceRenderDialog::mode() const {
    return (m_modeCombo != nullptr && m_modeCombo->currentIndex() == 1) ? Mode::Timeline
                                                                       : Mode::TemperatureSweep;
}

QVector<long long> SequenceRenderDialog::timelineTicks() const {
    QVector<long long> ticks;
    if (mode() != Mode::Timeline || !m_timeline.present) {
        return ticks;
    }
    const long long from = m_fromTick->value();
    const long long to = m_toTick->value();
    const long long every = std::max(1, m_everyTick->value());
    for (long long tick = from; tick <= to; tick += every) {
        ticks.push_back(tick);
    }
    return ticks;
}

QString SequenceRenderDialog::frameOutputPath(const int index) const {
    QString name;
    if (mode() == Mode::Timeline) {
        const QVector<long long> ticks = timelineTicks();
        if (index < 0 || index >= ticks.size()) {
            return {};
        }
        const long long tick = ticks.at(index);
        // Padded to five digits, matching the CLI's default template, so a
        // sequence rendered here and one rendered there sort the same way.
        name = m_nameTemplateEdit->text();
        if (name.isEmpty()) {
            name = QStringLiteral("frame_{tick}.exr");
        }
        name.replace(QStringLiteral("{tick}"),
                     QString::number(tick).rightJustified(5, QLatin1Char('0')));
        name.replace(QStringLiteral("{time_s}"),
                     QString::number(m_timeline.TimeOfTick(tick), 'f', 3));
        // A sweep template used unchanged in timeline mode would name every
        // frame the same thing; filling {index} keeps it distinguishable.
        name.replace(QStringLiteral("{index}"),
                     QString::number(index + 1).rightJustified(5, QLatin1Char('0')));
    } else {
        name = frameOutputName(index);
    }
    return QDir(m_outputDirEdit->text()).filePath(name);
}

bool SequenceRenderDialog::writeFrame(const quantiloom::OfflineRenderOutput& output,
                                      const QString& exrPath, QString* error,
                                      const quantiloom::Config& config,
                                      const quantiloom::SpectralMode mode,
                                      const quantiloom::camera::CameraOutput* products) {
    // The hyperspectral path streams itself to disk band by band; there is no
    // frame here to write.
    if (output.wroteItsOwnOutput) {
        return true;
    }
    if (output.radiance.data.empty()) {
        if (error != nullptr) *error = tr("the renderer returned an empty frame");
        return false;
    }
    // Read before anything is written: a frame whose preview cannot be built
    // should not leave its EXR behind. onStartOrCancel() has already refused a
    // misspelt operator, so this is the same check made where the value is used.
    const auto mapping = quantiloom::ReadDisplayMapping(config);
    if (!mapping) {
        if (error != nullptr) *error = QString::fromStdString(mapping.error());
        return false;
    }

    QDir().mkpath(QFileInfo(exrPath).absolutePath());
    std::unique_ptr<quantiloom::dataset::ExportSession> session;
    if (config.GetBool("dataset.metadata", true)) {
        const auto found = output.radiance.metadata.find("quantiloom_provenance");
        if (found == output.radiance.metadata.end()) {
            if (error) *error = tr("The renderer did not return export metadata.");
            return false;
        }
        auto created = quantiloom::dataset::ExportSession::Create(
            exrPath.toStdString(), config, {found->second});
        if (!created) {
            if (error) *error = QString::fromStdString(created.error());
            return false;
        }
        session = std::move(created.value());
    }
    const auto write = [&](const QString& path, const quantiloom::Image& image, bool png) {
        if (session) {
            const auto name = QFileInfo(path).fileName().toStdString();
            const auto result = session->WriteImage(name, name, image, "{}");
            if (!result && error) *error = QString::fromStdString(result.error());
            return result.has_value();
        }
        return png ? quantiloom::ImageIO::WritePNG(path.toStdString(), image)
                   : quantiloom::ImageIO::WriteEXR(path.toStdString(), image);
    };
    if (!write(exrPath, output.radiance, false)) {
        // The write lambda already stored the session's own error when one
        // exists; the generic message is only the fallback.
        if (error != nullptr && error->isEmpty()) {
            *error = tr("could not write %1").arg(exrPath);
        }
        return false;
    }

    // A PNG beside it, the way the CLI writes one: the EXR is the measurement
    // and the PNG is what a person flicks through, so the physical radiance is
    // brought into display range by the same operator the CLI uses -- written
    // raw it is all black in an IR band and all white under a measured sun.
    const QString pngPath =
        QFileInfo(exrPath).absolutePath() + QLatin1Char('/') + QFileInfo(exrPath).completeBaseName() +
        QStringLiteral(".png");
    std::optional<quantiloom::Image> built;
    if (!(products && products->display)) {
        built = quantiloom::BuildPreviewImage(output.radiance, mode, mapping.value());
    }
    const quantiloom::Image& preview = built ? *built : products->display->image;
    if (!write(pngPath, preview, true)) {
        if (error && error->isEmpty()) {
            *error = tr("could not write %1").arg(pngPath);
        }
        return false;
    }
    if (products && !offlineexport::writeCameraProducts(*products, exrPath, error,
                                                        session.get())) {
        return false;
    }
    if (session) {
        const auto committed = session->Commit();
        if (!committed) {
            if (error) *error = QString::fromStdString(committed.error());
            return false;
        }
    }
    return true;
}

void SequenceRenderDialog::onModeChanged() {
    const bool timeline = mode() == Mode::Timeline;
    m_sweepPage->setVisible(!timeline);
    m_timelinePage->setVisible(timeline);
    // The manifest is a list of configs with one override each, which is what
    // the sweep is. A timeline run is one config and a tick range, so the CLI
    // command for it goes in the preview instead.
    // Only the other mode's default is swapped out. A template the user wrote
    // is theirs, and {index} works in both modes.
    const QString sweepDefault = QStringLiteral("frame_{index}_{temperature}K.exr");
    const QString timelineDefault = QStringLiteral("frame_{tick}.exr");
    if (timeline && m_nameTemplateEdit->text() == sweepDefault) {
        m_nameTemplateEdit->setText(timelineDefault);
    } else if (!timeline && m_nameTemplateEdit->text() == timelineDefault) {
        m_nameTemplateEdit->setText(sweepDefault);
    }
    updateModeText();
    updatePreview();
    adjustSize();
}

void SequenceRenderDialog::updatePreview() {
    if (mode() == Mode::Timeline) {
        const QVector<long long> ticks = timelineTicks();
        QString text;
        QTextStream out(&text);
        const int shown = qMin(ticks.size(), 4);
        const auto line = [this, &ticks](int i) {
            return tr("%1 — tick %2, %3 s")
                .arg(QFileInfo(frameOutputPath(i)).fileName())
                .arg(ticks.at(i))
                .arg(m_timeline.TimeOfTick(ticks.at(i)), 0, 'f', 3);
        };
        for (int i = 0; i < shown; ++i) {
            out << line(i) << "\n";
        }
        if (ticks.size() > shown + 1) out << "…\n";
        if (ticks.size() > shown) {
            out << line(ticks.size() - 1) << "\n";
        }
        m_previewEdit->setPlainText(text);
        if (!m_running) {
            m_statusLabel->setText(
                ticks.isEmpty()
                    ? tr("That tick range is empty.")
                    : tr("%n frame(s) at %1 samples each, on one device.", "",
                         static_cast<int>(ticks.size()))
                          .arg(m_spp->value()));
            m_startButton->setEnabled(!ticks.isEmpty());
            m_manifestButton->setEnabled(!ticks.isEmpty());
        }
        return;
    }

    const int frames = m_frameCount->value();
    QString text;
    QTextStream out(&text);

    const int shown = qMin(frames, 4);
    const auto line = [this](int i) {
        return tr("%1 — %2 K").arg(frameOutputName(i)).arg(frameTemperature(i), 0, 'f', 1);
    };
    for (int i = 0; i < shown; ++i) {
        out << line(i) << "\n";
    }
    if (frames > shown + 1) {
        out << "…\n";
    }
    if (frames > shown) {
        out << line(frames - 1) << "\n";
    }
    m_previewEdit->setPlainText(text);

    if (m_running) {
        return;
    }
    // Both buttons are set either way: coming back from an empty tick range
    // in Timeline mode left them disabled here.
    const bool canRun = !m_materialNames.isEmpty();
    m_startButton->setEnabled(canRun);
    m_manifestButton->setEnabled(canRun);
    if (!canRun) {
        m_statusLabel->setText(tr("The open scene has no materials to sweep."));
    } else {
        m_statusLabel->setText(
            tr("%n frame(s) at %1 samples each.", "", frames).arg(m_spp->value()));
    }
}

void SequenceRenderDialog::onSweepChanged() {
    updatePreview();
}

void SequenceRenderDialog::onBrowseOutputDir() {
    const QString dir = QFileDialog::getExistingDirectory(
        this, tr("Sequence Output Directory"), m_outputDirEdit->text());
    if (!dir.isEmpty()) {
        m_outputDirEdit->setText(dir);
    }
}

QString SequenceRenderDialog::frameOverrideToml(const int index) const {
    // Keep this as a standalone override document. Reopening [renderer] or an
    // existing material table at the end of the base document is invalid TOML;
    // Config::MergedWith applies this layer after each document parses on its own.
    const QString outputPath =
        QDir(m_outputDirEdit->text()).filePath(frameOutputName(index));

    QString toml;
    QTextStream out(&toml);
    out << "[material_overrides." << tomlQuoted(m_materialCombo->currentText()) << "]\n"
        << "ir_temperature_k = " << QString::number(frameTemperature(index), 'f', 4) << "\n"
        << "\n[renderer]\n"
        << "output = " << tomlQuoted(
               QString(outputPath).replace(QLatin1Char('\\'), QLatin1String("/")))
        << "\n"
        << "spp = " << m_spp->value() << "\n";
    return toml;
}

void SequenceRenderDialog::onExportManifest() {
    const QString path = QFileDialog::getSaveFileName(
        this, tr("Export Batch Manifest"),
        QDir(m_outputDirEdit->text()).filePath(QStringLiteral("sequence.txt")),
        tr("Manifest (*.txt);;All files (*)"));
    if (path.isEmpty()) {
        return;
    }

    // The scene the manifest names has to be a file on disk, since the CLI
    // reads it rather than being handed a document.
    QString configPath = m_baseConfig.baseDir;
    const QString scenePath = m_baseConfig.gltfPath.isEmpty() ? m_baseConfig.usdPath
                                                              : m_baseConfig.gltfPath;
    Q_UNUSED(scenePath);
    configPath = QFileDialog::getOpenFileName(
        this, tr("Which configuration should the manifest name?"), m_baseConfig.baseDir,
        tr("Scene configuration (*.toml)"));
    if (configPath.isEmpty()) {
        return;
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Export Failed"),
                             tr("Cannot write %1").arg(path));
        return;
    }

    const QDir manifestDir = QFileInfo(path).absoluteDir();
    QTextStream out(&file);

    if (mode() == Mode::Timeline) {
        // A timeline is one config and a tick range, not a list of overridden
        // configs -- so the header is the command that renders it on one
        // device, and the lines below are the slow path for a machine that
        // would rather have a list.
        const QString relativeTimelineConfig = manifestDir.relativeFilePath(configPath);
        const QVector<long long> ticks = timelineTicks();
        // The frame number is replaced in the file name only: a directory that
        // happens to contain "00000" is part of the path, not the template.
        QString outputTemplate = manifestDir.relativeFilePath(frameOutputPath(0))
                                     .replace(QLatin1Char('\\'), QLatin1String("/"));
        const int nameStart = outputTemplate.lastIndexOf(QLatin1Char('/')) + 1;
        outputTemplate = outputTemplate.left(nameStart) +
            outputTemplate.mid(nameStart).replace(QStringLiteral("00000"),
                                                  QStringLiteral("{tick:05}"));
        out << "# Timeline sequence: ticks " << m_fromTick->value() << " to "
            << m_toTick->value() << " every " << m_everyTick->value() << ", "
            << ticks.size() << " frames.\n"
            << "#\n"
            << "# Render it with:  Quantiloom.exe sequence " << relativeTimelineConfig
            << " --from-tick " << m_fromTick->value()
            << " --to-tick " << m_toTick->value()
            << " --every " << m_everyTick->value()
            << " --output \"" << outputTemplate
            << "\"\n"
            << "#\n"
            << "# Batch lines below create independent devices per frame.\n"
            << "# For an enabled camera, use the sequence command above so every\n"
            << "# intermediate tick advances acquisition history.\n"
            << "# Batch preview: `batch " << QFileInfo(path).fileName()
            << "`:\n"
            << "\n";
        for (int i = 0; i < ticks.size(); ++i) {
            const QString outputPath = manifestDir.relativeFilePath(frameOutputPath(i));
            out << relativeTimelineConfig << " | timeline.time_s="
                << QString::number(m_timeline.TimeOfTick(ticks.at(i)), 'f', 6)
                << " renderer.output=\"" << QString(outputPath).replace(QLatin1Char('\\'),
                                                                        QLatin1String("/"))
                << "\" renderer.spp=" << m_spp->value() << "\n";
        }
        m_statusLabel->setText(tr("Manifest written to %1").arg(path));
        return;
    }

    out << "# Temperature sequence for " << m_materialCombo->currentText() << ": "
        << m_frameCount->value() << " frames, "
        << QString::number(m_startTemp->value(), 'f', 1) << " K to "
        << QString::number(m_endTemp->value(), 'f', 1) << " K.\n"
        << "#\n"
        << "# Render it with:  Quantiloom.exe batch " << QFileInfo(path).fileName() << "\n"
        << "\n";

    const QString relativeConfig = manifestDir.relativeFilePath(configPath);
    for (int i = 0; i < m_frameCount->value(); ++i) {
        const QString outputPath =
            manifestDir.relativeFilePath(QDir(m_outputDirEdit->text())
                                             .filePath(frameOutputName(i)));
        // Quoted like the in-process override: a material named with a space
        // or a dot is otherwise a different key, or not a key at all.
        out << relativeConfig << " | material_overrides."
            << tomlQuoted(m_materialCombo->currentText()) << ".ir_temperature_k="
            << QString::number(frameTemperature(i), 'f', 4)
            << " renderer.output=\"" << QString(outputPath).replace(QLatin1Char('\\'),
                                                                    QLatin1String("/"))
            << "\" renderer.spp=" << m_spp->value() << "\n";
    }

    m_statusLabel->setText(tr("Manifest written to %1").arg(path));
}

void SequenceRenderDialog::onStartOrCancel() {
    if (m_running) {
        // Between frames, not mid-trace: a frame abandoned halfway is a file
        // that exists and is wrong, which is worse than one that does not.
        m_cancelled->store(true);
        m_startButton->setEnabled(false);
        m_statusLabel->setText(tr("Stopping after this frame..."));
        return;
    }

    if (documentProvider) {
        // Modeless: the document may have changed since the dialog opened.
        m_baseConfig = documentProvider();
    }
    ConfigManager manager;
    const QString baseToml = manager.exportConfigToString(m_baseConfig);
    if (baseToml.isEmpty()) {
        QMessageBox::warning(this, tr("Sequence Failed"),
                             tr("The open document could not be written as TOML."));
        return;
    }

    // The CLI refuses a misspelt preview_tonemap before the render is paid
    // for; so does this. Both modes render the document this was read from, so
    // the base TOML answers for every frame. A TOML that does not parse is
    // reported by the frame that parses it.
    if (const auto base = quantiloom::Config::Parse(baseToml.toStdString()); base.has_value()) {
        if (const auto mapping = quantiloom::ReadDisplayMapping(base.value()); !mapping) {
            QMessageBox::warning(this, tr("Sequence Failed"),
                                 QString::fromStdString(mapping.error()));
            return;
        }
    }

    QDir().mkpath(m_outputDirEdit->text());

    if (mode() == Mode::Timeline) {
        startTimelineRun();
        return;
    }
    startSweepRun(baseToml);
}

void SequenceRenderDialog::startSweepRun(const QString& baseToml) {
    QStringList overrides;
    const int frameCount = m_frameCount->value();
    overrides.reserve(frameCount);
    QStringList paths;
    paths.reserve(frameCount);
    for (int i = 0; i < frameCount; ++i) {
        overrides << frameOverrideToml(i);
        paths << frameOutputPath(i);
    }

    m_running = true;
    m_cancelled->store(false);
    m_closeWhenStopped = false;
    m_startButton->setText(tr("Stop"));
    setInputsEnabled(false);
    m_progress->setVisible(true);
    m_progress->setValue(0);

    QPointer<SequenceRenderDialog> self(this);
    const QString baseDir = m_baseConfig.baseDir;
    // The run's own share of the cancel flag. The worker reads it between
    // frames, and `m_worker` is cleared the moment the result is posted -- so
    // a worker reaching it through `this` would be the one place a destroyed
    // dialog is still dereferenced.
    const auto cancelFlag = m_cancelled;
    m_worker = QThread::create([self, cancelFlag, baseToml, overrides, paths, frameCount, baseDir] {
        QString error;
        int rendered = 0;
        std::optional<quantiloom::Config> baseConfig;
        std::unique_ptr<quantiloom::RenderDevice> device;

        for (int i = 0; i < frameCount; ++i) {
            if (cancelFlag->load()) break;

            QMetaObject::invokeMethod(self, [self, i, frameCount] {
                if (!self) return;
                self->m_statusLabel->setText(
                    tr("Frame %1 of %2...").arg(i + 1).arg(frameCount));
                self->m_progress->setValue(i * 100 / frameCount);
            }, Qt::QueuedConnection);

            try {
                if (!baseConfig) {
                    auto parsed = quantiloom::Config::Parse(baseToml.toStdString());
                    if (!parsed.has_value()) {
                        error = tr("Frame %1 is not valid TOML: %2")
                                    .arg(i + 1)
                                    .arg(QString::fromStdString(parsed.error()));
                        break;
                    }
                    baseConfig.emplace(std::move(parsed.value()));
                }
                auto parsedOverride =
                    quantiloom::Config::Parse(overrides.at(i).toStdString());
                if (!parsedOverride.has_value()) {
                    error = tr("Frame %1 is not valid TOML: %2")
                                .arg(i + 1)
                                .arg(QString::fromStdString(parsedOverride.error()));
                    break;
                }
                auto config = baseConfig->MergedWith(parsedOverride.value());
                if (!device) {
                    auto created = quantiloom::RenderDevice::Create();
                    if (!created.has_value()) {
                        error = tr("Frame %1: %2").arg(i + 1)
                                    .arg(QString::fromStdString(created.error()));
                        break;
                    }
                    device = std::move(created.value());
                }
                // Each frame has a distinct scene and renderer, but their
                // scene-independent GPU resources are shared across this
                // sequential worker. The device outlives every renderer here
                // and remains separate from the viewport's device.
                auto init = offlineexport::rendererInit(baseDir);
                init.sharedDevice = device.get();
                auto renderer = quantiloom::OfflineRenderer::Create(config, init);
                if (!renderer.has_value()) {
                    error = tr("Frame %1: %2").arg(i + 1)
                                .arg(QString::fromStdString(renderer.error()));
                    break;
                }
                auto output = renderer.value()->Render();
                if (!output.error.empty()) {
                    error = tr("Frame %1: %2").arg(i + 1)
                                .arg(QString::fromStdString(output.error));
                    break;
                }
                // A temperature sweep contains independent scenes, so each
                // sample starts its own detector history and configured warmup.
                // Publish its camera products in the same session as radiance.
                std::optional<quantiloom::camera::CameraOutput> products;
                const auto& cameraConfig = renderer.value()->GetCameraConfig();
                if (cameraConfig.enabled) {
                    quantiloom::camera::CaptureState cameraState;
                    const double time = renderer.value()->GetTimelineInfo().current_s;
                    cameraState.frameTimeSeconds = time;
                    if (cameraConfig.warmup.seconds > 0.0) {
                        const auto warmed = renderer.value()->WarmUpCamera(
                            cameraState, cameraConfig.warmup.seconds,
                            cameraConfig.readout.framePeriodSeconds);
                        if (!warmed) {
                            error = tr("Frame %1: %2").arg(i + 1)
                                        .arg(QString::fromStdString(warmed.error()));
                            break;
                        }
                    }
                    auto captured = renderer.value()->CaptureCamera(cameraState, time);
                    if (!captured) {
                        error = tr("Frame %1: %2").arg(i + 1)
                                    .arg(QString::fromStdString(captured.error()));
                        break;
                    }
                    products = std::move(captured.value());
                }
                // The renderer hands back an image and writes nothing; the
                // caller does, in the CLI too. Without this the dialog rendered
                // every frame and threw it away while reporting them written.
                QString writeError;
                if (!writeFrame(output, paths.at(i), &writeError, config,
                                renderer.value()->Params().mode,
                                products ? &*products : nullptr)) {
                    error = tr("Frame %1: %2").arg(i + 1).arg(writeError);
                    break;
                }
                ++rendered;
            } catch (const std::exception& e) {
                error = tr("Frame %1 failed: %2").arg(i + 1)
                            .arg(QString::fromLatin1(e.what()));
                break;
            }
        }

        const bool cancelled = cancelFlag->load();
        QMetaObject::invokeMethod(self, [self, error, rendered, frameCount, cancelled] {
            if (!self) return;
            if (!error.isEmpty()) {
                self->finish(false, error);
            } else if (cancelled) {
                self->finish(true, tr("Stopped after %1 of %2 frames.")
                                       .arg(rendered).arg(frameCount));
            } else {
                self->finish(true, tr("%n frame(s) written.", "", rendered));
            }
        }, Qt::QueuedConnection);
    });
    connect(m_worker, &QThread::finished, m_worker, &QObject::deleteLater);
    m_worker->start();
}

void SequenceRenderDialog::startTimelineRun() {
    ConfigManager manager;
    // The document as it stands, once. Nothing is overridden per frame: what
    // changes between frames is the clock, and the clock is not a config key
    // the renderer re-reads.
    SceneConfig config = m_baseConfig;
    config.spp = static_cast<uint32_t>(m_spp->value());
    const QString toml = manager.exportConfigToString(config);
    if (toml.isEmpty()) {
        QMessageBox::warning(this, tr("Sequence Failed"),
                             tr("The open document could not be written as TOML."));
        return;
    }

    const QVector<long long> ticks = timelineTicks();
    QStringList paths;
    paths.reserve(ticks.size());
    for (int i = 0; i < ticks.size(); ++i) {
        paths << frameOutputPath(i);
    }

    m_running = true;
    m_cancelled->store(false);
    m_closeWhenStopped = false;
    m_startButton->setText(tr("Stop"));
    setInputsEnabled(false);
    m_progress->setVisible(true);
    m_progress->setValue(0);

    const int frameCount = ticks.size();
    const QString baseDir = m_baseConfig.baseDir;

    QPointer<SequenceRenderDialog> self(this);
    const auto timeline = m_timeline;
    const long long firstTick = m_fromTick->value();
    const long long lastTick = m_toTick->value();
    const int everyTick = m_everyTick->value();
    // Same share as the sweep takes, for the same reason.
    const auto cancelFlag = m_cancelled;
    m_worker = QThread::create([self, cancelFlag, toml, paths, frameCount, baseDir,
                                timeline, firstTick, lastTick, everyTick] {
        QString error;
        int rendered = 0;

        try {
            auto parsed = quantiloom::Config::Parse(toml.toStdString());
            if (!parsed.has_value()) {
                error = tr("The document is not valid TOML: %1")
                            .arg(QString::fromStdString(parsed.error()));
            } else {
                // ONE renderer for the whole run. That is the whole difference
                // from the sweep beside it: the scene is loaded once, the
                // acceleration structure built once, the thermal geometry
                // schedule measured once, and its trajectory stepped forward
                // between frames rather than restarted from the beginning.
                const auto init = offlineexport::rendererInit(baseDir);
                auto renderer = quantiloom::OfflineRenderer::Create(parsed.value(), init);
                if (!renderer.has_value()) {
                    error = QString::fromStdString(renderer.error());
                } else {
                    quantiloom::camera::CaptureState cameraState;
                    const auto& cameraConfig = renderer.value()->GetCameraConfig();
                    if (cameraConfig.enabled && cameraConfig.warmup.seconds > 0.0) {
                        cameraState.frameTimeSeconds = timeline.TimeOfTick(firstTick);
                        const auto warmed = renderer.value()->WarmUpCamera(
                            cameraState, cameraConfig.warmup.seconds,
                            cameraConfig.readout.framePeriodSeconds);
                        if (!warmed) error = QString::fromStdString(warmed.error());
                    }
                    const double firstTime = timeline.TimeOfTick(firstTick);
                    quantiloom::u64 nextDeviceSlot = 0;
                    quantiloom::u64 cachedDeviceSlot =
                        std::numeric_limits<quantiloom::u64>::max();
                    std::optional<quantiloom::camera::CameraOutput> products;
                    int i = 0;
                    for (long long tick = firstTick; error.isEmpty() && tick <= lastTick;
                         tick += everyTick) {
                        if (cancelFlag->load()) break;
                        const double time = timeline.TimeOfTick(tick);
                        quantiloom::u64 targetDeviceSlot = 0;
                        if (cameraConfig.enabled) {
                            const auto target = quantiloom::camera::CameraAcquisitionIndexAt(
                                firstTime, cameraConfig.readout.framePeriodSeconds, time);
                            if (!target) {
                                error = tr("Tick %1: %2").arg(tick)
                                            .arg(QString::fromStdString(target.error()));
                                break;
                            }
                            targetDeviceSlot = target.value();
                            while (nextDeviceSlot < targetDeviceSlot) {
                                const auto at = quantiloom::camera::CameraAcquisitionTimeAt(
                                    firstTime, cameraConfig.readout.framePeriodSeconds,
                                    nextDeviceSlot);
                                if (!at) {
                                    error = tr("Tick %1: %2").arg(tick)
                                                .arg(QString::fromStdString(at.error()));
                                    break;
                                }
                                const auto advanced = renderer.value()->AdvanceCameraState(
                                    cameraState, at.value());
                                if (!advanced) {
                                    error = tr("Tick %1: %2").arg(tick)
                                                .arg(QString::fromStdString(advanced.error()));
                                    break;
                                }
                                ++nextDeviceSlot;
                            }
                            if (!error.isEmpty()) break;
                        }

                        QMetaObject::invokeMethod(self, [self, i, frameCount] {
                            if (!self) return;
                            self->m_statusLabel->setText(
                                tr("Frame %1 of %2...").arg(i + 1).arg(frameCount));
                            self->m_progress->setValue(i * 100 / frameCount);
                        }, Qt::QueuedConnection);

                        auto moved = renderer.value()->SetTimelineTime(time);
                        if (!moved) {
                            error = tr("Frame %1: %2").arg(i + 1)
                                        .arg(QString::fromStdString(moved.error()));
                            break;
                        }
                        auto output = renderer.value()->Render();
                        if (!output.error.empty()) {
                            error = tr("Frame %1: %2").arg(i + 1)
                                        .arg(QString::fromStdString(output.error));
                            break;
                        }
                        if (cameraConfig.enabled && cachedDeviceSlot != targetDeviceSlot) {
                            const auto at = quantiloom::camera::CameraAcquisitionTimeAt(
                                firstTime, cameraConfig.readout.framePeriodSeconds,
                                targetDeviceSlot);
                            if (!at) {
                                error = tr("Tick %1: %2").arg(tick)
                                            .arg(QString::fromStdString(at.error()));
                                break;
                            }
                            auto captured = renderer.value()->CaptureCamera(
                                cameraState, at.value());
                            if (!captured) {
                                error = tr("Frame %1: %2").arg(i + 1)
                                            .arg(QString::fromStdString(captured.error()));
                                break;
                            }
                            products = std::move(captured.value());
                            cachedDeviceSlot = targetDeviceSlot;
                            nextDeviceSlot = targetDeviceSlot + 1;
                        }
                        QString writeError;
                        if (!writeFrame(output, paths.at(i), &writeError, parsed.value(),
                                        renderer.value()->Params().mode,
                                        products ? &*products : nullptr)) {
                            error = tr("Frame %1: %2").arg(i + 1).arg(writeError);
                            break;
                        }
                        ++rendered;
                        ++i;
                    }
                }
            }
        } catch (const std::exception& e) {
            error = tr("The sequence failed: %1").arg(QString::fromLatin1(e.what()));
        }

        const bool cancelled = cancelFlag->load();
        QMetaObject::invokeMethod(self, [self, error, rendered, frameCount, cancelled] {
            if (!self) return;
            if (!error.isEmpty()) {
                self->finish(false, error);
            } else if (cancelled) {
                self->finish(true, tr("Stopped after %1 of %2 frames.")
                                       .arg(rendered).arg(frameCount));
            } else {
                self->finish(true, tr("%n frame(s) written.", "", rendered));
            }
        }, Qt::QueuedConnection);
    });
    connect(m_worker, &QThread::finished, m_worker, &QObject::deleteLater);
    m_worker->start();
}

void SequenceRenderDialog::finish(const bool success, const QString& message) {
    m_running = false;
    // Cleared while the thread may still be returning from run(): the result
    // is posted as the worker's last statement, and deleteLater is already
    // connected, so the object outlives its own pointer here. The destructor
    // relies on exactly that -- a finished run left m_worker null.
    m_worker = nullptr;
    m_startButton->setText(tr("Render"));
    m_startButton->setEnabled(true);
    setInputsEnabled(true);
    m_progress->setValue(success ? 100 : 0);
    m_progress->setVisible(success);
    m_statusLabel->setText(message);

    if (m_closeWhenStopped) {
        // The user already asked to close; a failure box now would answer a
        // question nobody is waiting on.
        QDialog::reject();
        return;
    }
    if (!success) {
        QMessageBox::warning(this, tr("Sequence Failed"), message);
    }
}
