/**
 * @file DisplayMappingPanel.cpp
 * @brief The tone operator and palette the render is displayed with
 */

#include "DisplayMappingPanel.hpp"

#include "../ui/ModeCatalog.hpp"
#include "../ui/UiStyle.hpp"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QAbstractSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QFormLayout>

using quantiloom::DisplayMapTone;
using quantiloom::DisplayPalette;

DisplayMappingPanel::DisplayMappingPanel(QWidget* parent)
    : PanelBase(parent)
{
    setObjectName(panelId());
    setupUi();
    // Every value here is applied as it changes -- a display pass -- so it is
    // applied when committed, not once per keystroke.
    for (QAbstractSpinBox* spin : findChildren<QAbstractSpinBox*>()) {
        spin->setKeyboardTracking(false);
    }
}

QString DisplayMappingPanel::panelTitle() const {
    return tr("Display Mapping");
}

void DisplayMappingPanel::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 4, 4, 4);
    mainLayout->setSpacing(8);

    m_infoLabel = new QLabel(this);
    m_infoLabel->setWordWrap(true);
    bindStyle([this] { uistyle::applyHintStyle(m_infoLabel); });
    bindText([this] {
        // Spelling out the scope here and in the export menu entries is the
        // whole point: users could not tell which of the two images they were
        // getting.
        m_infoLabel->setText(tr(
            "The only tone mapping the viewport has. An infrared render sits far below "
            "the displayable range and is black without it. The mapping is saved in the "
            "scene file and the PNG beside every EXR uses it too; the EXR and the "
            "readouts keep their raw values."));
    });
    mainLayout->addWidget(m_infoLabel);

    m_autoLabel = new QLabel(this);
    bindStyle([this] { uistyle::applyHintStyle(m_autoLabel); });
    bindText([this] { updateAutoLabel(); });
    mainLayout->addWidget(m_autoLabel);

    m_settingsGroup = new QGroupBox(this);
    auto* settingsLayout = new QFormLayout(m_settingsGroup);

    const auto notify = [this] { onSettingChanged(); };

    // ------------------------------------------------------------------
    // Stage one: contrast
    // ------------------------------------------------------------------
    m_toneCombo = new QComboBox();
    for (const DisplayMapTone tone : catalog::displayMapTones()) {
        m_toneCombo->addItem(QString(), static_cast<int>(tone));
    }
    connect(m_toneCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this, notify](int index) {
                if (m_suppressSignals) return;
                m_params.tone = static_cast<DisplayMapTone>(m_toneCombo->itemData(index).toInt());
                updateControlAvailability();
                notify();
            });
    m_toneCaption = new QLabel(m_settingsGroup);
    settingsLayout->addRow(m_toneCaption, m_toneCombo);

    // ------------------------------------------------------------------
    // Stage two: colour
    // ------------------------------------------------------------------
    m_paletteCombo = new QComboBox();
    for (const DisplayPalette palette : catalog::displayPalettes()) {
        m_paletteCombo->addItem(QString(), static_cast<int>(palette));
    }
    connect(m_paletteCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this, notify](int index) {
                if (m_suppressSignals) return;
                m_params.palette =
                    static_cast<DisplayPalette>(m_paletteCombo->itemData(index).toInt());
                updateControlAvailability();
                notify();
            });
    m_paletteCaption = new QLabel(m_settingsGroup);
    settingsLayout->addRow(m_paletteCaption, m_paletteCombo);

    // ------------------------------------------------------------------
    // What each operator reads
    // ------------------------------------------------------------------
    m_exposureSpin = new QDoubleSpinBox();
    m_exposureSpin->setRange(1e-4, 1e4);
    m_exposureSpin->setDecimals(4);
    m_exposureSpin->setStepType(QAbstractSpinBox::AdaptiveDecimalStepType);
    m_exposureSpin->setValue(1.0);
    connect(m_exposureSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
            [this, notify](double v) {
                if (m_suppressSignals) return;
                m_params.exposure = static_cast<float>(v);
                notify();
            });
    m_exposureCaption = new QLabel(m_settingsGroup);
    settingsLayout->addRow(m_exposureCaption, m_exposureSpin);

    m_contrastSpin = new QDoubleSpinBox();
    m_contrastSpin->setRange(2.0, 100000.0);
    m_contrastSpin->setDecimals(1);
    m_contrastSpin->setStepType(QAbstractSpinBox::AdaptiveDecimalStepType);
    m_contrastSpin->setValue(800.0);
    connect(m_contrastSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
            [this, notify](double v) {
                if (m_suppressSignals) return;
                m_params.contrast = static_cast<float>(v);
                notify();
            });
    m_contrastCaption = new QLabel(m_settingsGroup);
    settingsLayout->addRow(m_contrastCaption, m_contrastSpin);

    // ------------------------------------------------------------------
    // The window the percentile-driven operators work in
    // ------------------------------------------------------------------
    auto* windowRow = new QHBoxLayout();
    m_percentileLowSpin = new QDoubleSpinBox();
    m_percentileLowSpin->setRange(0.0, 49.99);
    m_percentileLowSpin->setSingleStep(0.5);
    m_percentileLowSpin->setDecimals(2);   // 0.25 % must survive a round trip
    m_percentileLowSpin->setSuffix(QStringLiteral(" %"));
    m_percentileLowSpin->setValue(1.0);
    m_percentileHighSpin = new QDoubleSpinBox();
    m_percentileHighSpin->setRange(50.0, 100.0);
    m_percentileHighSpin->setSingleStep(0.5);
    m_percentileHighSpin->setDecimals(2);
    m_percentileHighSpin->setSuffix(QStringLiteral(" %"));
    m_percentileHighSpin->setValue(99.0);
    connect(m_percentileLowSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
            [this, notify](double v) {
                if (m_suppressSignals) return;
                m_params.percentileLow = static_cast<float>(v);
                notify();
            });
    connect(m_percentileHighSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
            [this, notify](double v) {
                if (m_suppressSignals) return;
                m_params.percentileHigh = static_cast<float>(v);
                notify();
            });
    // A word between the two ends, which used to be two bare numbers side by
    // side with the meaning only in their tooltips.
    m_windowToLabel = new QLabel(m_settingsGroup);
    windowRow->addWidget(m_percentileLowSpin, 1);
    windowRow->addWidget(m_windowToLabel);
    windowRow->addWidget(m_percentileHighSpin, 1);
    m_windowCaption = new QLabel(m_settingsGroup);
    settingsLayout->addRow(m_windowCaption, windowRow);

    m_clipLimitSpin = new QDoubleSpinBox();
    m_clipLimitSpin->setRange(1.0, 100.0);
    m_clipLimitSpin->setSingleStep(0.5);
    m_clipLimitSpin->setValue(2.0);
    m_clipLimitSpin->setDecimals(1);
    connect(m_clipLimitSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
            [this, notify](double v) {
                if (m_suppressSignals) return;
                m_params.clipLimit = static_cast<float>(v);
                notify();
            });
    m_clipCaption = new QLabel(m_settingsGroup);
    settingsLayout->addRow(m_clipCaption, m_clipLimitSpin);

    m_tileSizeCombo = new QComboBox();
    m_tileSizeCombo->addItem(QString(), 4);
    m_tileSizeCombo->addItem(QString(), 8);
    m_tileSizeCombo->addItem(QString(), 16);
    m_tileSizeCombo->addItem(QString(), 32);
    m_tileSizeCombo->setCurrentIndex(1);  // 8x8 default
    connect(m_tileSizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this, notify](int index) {
                if (m_suppressSignals) return;
                m_params.tileSize = m_tileSizeCombo->itemData(index).toInt();
                notify();
            });
    m_tileCaption = new QLabel(m_settingsGroup);
    settingsLayout->addRow(m_tileCaption, m_tileSizeCombo);

    m_channelGroup = new QGroupBox(m_settingsGroup);
    auto* modeLayout = new QVBoxLayout(m_channelGroup);

    m_luminanceOnlyRadio = new QRadioButton(m_channelGroup);
    m_luminanceOnlyRadio->setChecked(true);
    connect(m_luminanceOnlyRadio, &QRadioButton::toggled, this, [this, notify](bool checked) {
        if (m_suppressSignals) return;
        m_params.luminanceOnly = checked;
        notify();
    });
    m_allChannelsRadio = new QRadioButton(m_channelGroup);

    auto* buttonGroup = new QButtonGroup(this);
    buttonGroup->addButton(m_luminanceOnlyRadio);
    buttonGroup->addButton(m_allChannelsRadio);

    modeLayout->addWidget(m_luminanceOnlyRadio);
    modeLayout->addWidget(m_allChannelsRadio);
    settingsLayout->addRow(m_channelGroup);

    mainLayout->addWidget(m_settingsGroup);
    mainLayout->addStretch();

    bindText([this] {
        m_settingsGroup->setTitle(tr("Display Settings"));

        m_toneCaption->setText(tr("Tone operator:"));
        for (int i = 0; i < m_toneCombo->count(); ++i) {
            m_toneCombo->setItemText(i, catalog::displayMapToneLabel(static_cast<DisplayMapTone>(
                                            m_toneCombo->itemData(i).toInt())));
        }
        m_toneCombo->setToolTip(
            tr("How the render's range is mapped to the screen.\n"
               "Auto: Local for a colour image, Scale for a band.\n"
               "Scale, Fixed and Equalize map the whole image the same way, so equal "
               "values stay equally bright — what a thermogram needs.\n"
               "Local and CLAHE are not monotone across the frame: read no radiance or "
               "temperature off them.\n"
               "The EXR and the readouts are unaffected. The PNG beside every EXR uses "
               "the same mapping, except CLAHE, which the PNG writes as Equalize."));

        m_paletteCaption->setText(tr("Palette:"));
        for (int i = 0; i < m_paletteCombo->count(); ++i) {
            m_paletteCombo->setItemText(i, catalog::displayPaletteLabel(static_cast<DisplayPalette>(
                                              m_paletteCombo->itemData(i).toInt())));
        }
        m_paletteCombo->setToolTip(
            tr("Colouring only — it changes no contrast.\n"
               "Anything but greyscale replaces the image's own colour, which is what "
               "false colour means."));

        m_exposureCaption->setText(tr("Exposure:"));
        m_exposureSpin->setToolTip(
            tr("Fixed exposure: the multiplier on radiance. 1 shows the raw radiance, "
               "with 1.0 as white."));

        m_contrastCaption->setText(tr("Contrast:"));
        m_contrastSpin->setToolTip(
            tr("Local, colour image: the largest brightest-to-darkest ratio of the "
               "large-scale lighting that is kept on screen."));

        m_windowCaption->setText(tr("Range window:"));
        m_windowToLabel->setText(tr("to"));
        m_percentileLowSpin->setToolTip(
            tr("Low percentile of the range to map from. Above zero, so a single cold "
               "pixel does not decide what the rest of the image looks like."));
        m_percentileHighSpin->setToolTip(
            tr("High percentile of the range to map to. Below 100 for the same reason."));

        m_clipCaption->setText(tr("Clip limit:"));
        m_clipLimitSpin->setToolTip(tr("How far equalization may push contrast.\n"
                                       "1.0 = no clipping (full equalization)\n"
                                       "2.0-4.0 = typical range for infrared"));

        // A count of tiles per axis (DisplayMappingParams::tileSize), not a size
        // in pixels: "Tile size" beside "smaller tiles = more local" read the
        // wrong way round.
        m_tileCaption->setText(tr("Tile grid:"));
        m_tileSizeCombo->setItemText(0, tr("4 × 4 tiles"));
        m_tileSizeCombo->setItemText(1, tr("8 × 8 tiles (default)"));
        m_tileSizeCombo->setItemText(2, tr("16 × 16 tiles"));
        m_tileSizeCombo->setItemText(3, tr("32 × 32 tiles"));
        m_tileSizeCombo->setToolTip(tr("How many tiles CLAHE divides the image into, per axis.\n"
                                       "More tiles = more local contrast.\n"
                                       "Fewer tiles = more global contrast."));

        m_channelGroup->setTitle(tr("Processing mode"));
        m_luminanceOnlyRadio->setText(tr("Luminance only (recommended)"));
        m_luminanceOnlyRadio->setToolTip(tr("Map the luminance and scale the channels by "
                                            "the result,\npreserving colour information."));
        m_allChannelsRadio->setText(tr("All channels"));
        m_allChannelsRadio->setToolTip(tr("Map each RGB channel independently.\n"
                                          "May cause colour shifts."));
    });

    updateControlAvailability();
}

void DisplayMappingPanel::retranslateUi() {
    PanelBase::retranslateUi();
}

void DisplayMappingPanel::updateAutoLabel() {
    if (m_cameraSimulation) {
        m_autoLabel->setText(tr("Auto: the camera's own display"));
    } else if (quantiloom::ResolveDisplayTone(DisplayMapTone::Auto, m_mode) ==
               DisplayMapTone::Local) {
        m_autoLabel->setText(tr("Auto: Local (colour image)"));
    } else {
        m_autoLabel->setText(tr("Auto: Scale (band)"));
    }
}

void DisplayMappingPanel::updateControlAvailability() {
    // Auto under the camera simulation shows the camera's product unmapped, so
    // it reads none of the operator controls.
    const DisplayMapTone effective =
        (m_cameraSimulation && m_params.tone == DisplayMapTone::Auto)
            ? DisplayMapTone::Auto
            : quantiloom::ResolveDisplayTone(m_params.tone, m_mode);

    const bool fixed = effective == DisplayMapTone::Fixed;
    const bool local = effective == DisplayMapTone::Local;
    const bool equalizes =
        effective == DisplayMapTone::Equalize || effective == DisplayMapTone::Clahe;
    const bool tiled = effective == DisplayMapTone::Clahe;
    const bool windowed = effective == DisplayMapTone::Scale || equalizes;
    const bool grey = m_params.palette == DisplayPalette::Grey;

    m_exposureSpin->setEnabled(fixed);
    m_exposureCaption->setEnabled(fixed);
    m_contrastSpin->setEnabled(local);
    m_contrastCaption->setEnabled(local);
    m_percentileLowSpin->setEnabled(windowed);
    m_percentileHighSpin->setEnabled(windowed);
    m_windowCaption->setEnabled(windowed);
    m_windowToLabel->setEnabled(windowed);
    m_clipLimitSpin->setEnabled(equalizes);
    m_clipCaption->setEnabled(equalizes);
    m_tileSizeCombo->setEnabled(tiled);
    m_tileCaption->setEnabled(tiled);
    // A palette takes its colour from the scalar, so there is no colour left
    // for this to preserve.
    m_channelGroup->setEnabled(equalizes && grey);
}

void DisplayMappingPanel::setDisplayContext(quantiloom::SpectralMode mode, bool cameraSimulation) {
    m_mode = mode;
    m_cameraSimulation = cameraSimulation;
    updateAutoLabel();
    updateControlAvailability();
}

void DisplayMappingPanel::setParams(const quantiloom::DisplayMappingParams& params) {
    m_suppressSignals = true;
    m_params = params;

    // By value, never by index: the combos are refilled on a language change.
    m_toneCombo->setCurrentIndex(
        std::max(0, m_toneCombo->findData(static_cast<int>(params.tone))));
    m_paletteCombo->setCurrentIndex(
        std::max(0, m_paletteCombo->findData(static_cast<int>(params.palette))));
    const int tileIndex = m_tileSizeCombo->findData(params.tileSize);
    if (tileIndex >= 0) m_tileSizeCombo->setCurrentIndex(tileIndex);

    m_exposureSpin->setValue(static_cast<double>(params.exposure));
    m_contrastSpin->setValue(static_cast<double>(params.contrast));
    m_clipLimitSpin->setValue(static_cast<double>(params.clipLimit));
    m_percentileLowSpin->setValue(static_cast<double>(params.percentileLow));
    m_percentileHighSpin->setValue(static_cast<double>(params.percentileHigh));
    m_luminanceOnlyRadio->setChecked(params.luminanceOnly);
    m_allChannelsRadio->setChecked(!params.luminanceOnly);

    updateControlAvailability();
    m_suppressSignals = false;
}

quantiloom::DisplayMappingParams DisplayMappingPanel::params() const {
    return m_params;
}

void DisplayMappingPanel::onSettingChanged() {
    if (!m_suppressSignals) {
        emit mappingChanged(m_params);
    }
}
