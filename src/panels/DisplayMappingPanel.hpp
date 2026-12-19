/**
 * @file DisplayMappingPanel.hpp
 * @brief The tone operator and palette the render is displayed with
 */

#pragma once

#include "../ui/PanelBase.hpp"

#include <renderer/DisplayControl.hpp>

QT_BEGIN_NAMESPACE
class QLabel;
class QDoubleSpinBox;
class QComboBox;
class QGroupBox;
class QRadioButton;
QT_END_NAMESPACE

/**
 * @class DisplayMappingPanel
 * @brief Controls for the display path: how the render reaches the screen
 *
 * Not a beautifier. This is the only tone mapping the viewport has, so an
 * infrared render -- whose radiance sits two orders of magnitude below 1.0 --
 * is black until something here maps it into range.
 *
 * Two independent choices, and the panel is laid out to say so: a tone
 * operator that decides the contrast, and a palette that decides the colour.
 * The mapping is part of the document ([renderer] preview_*), and the PNG
 * beside every EXR is written with the same one. Exported EXRs and readouts
 * keep their raw values.
 */
class DisplayMappingPanel : public PanelBase {
    Q_OBJECT

public:
    explicit DisplayMappingPanel(QWidget* parent = nullptr);

    [[nodiscard]] QString panelTitle() const override;
    [[nodiscard]] QString panelId() const override { return QStringLiteral("display"); }
    void retranslateUi() override;

    void setParams(const quantiloom::DisplayMappingParams& params);
    [[nodiscard]] quantiloom::DisplayMappingParams params() const;

    /// What Auto resolves to depends on the spectral mode, and with the camera
    /// simulation on it is the camera's own display. Also decides which
    /// controls the effective tone reads.
    void setDisplayContext(quantiloom::SpectralMode mode, bool cameraSimulation);

signals:
    void mappingChanged(const quantiloom::DisplayMappingParams& params);

private slots:
    void onSettingChanged();

private:
    void setupUi();
    /// Grey out what the current tone operator and palette do not read, rather
    /// than hiding it: a control that vanishes takes the layout with it, and
    /// the user then cannot see that the setting still exists.
    void updateControlAvailability();
    void updateAutoLabel();

    bool m_suppressSignals = false;
    quantiloom::DisplayMappingParams m_params;
    quantiloom::SpectralMode m_mode = quantiloom::SpectralMode::RGB;
    bool m_cameraSimulation = false;

    QLabel* m_infoLabel = nullptr;
    QLabel* m_autoLabel = nullptr;
    QGroupBox* m_settingsGroup = nullptr;

    QComboBox* m_toneCombo = nullptr;
    QComboBox* m_paletteCombo = nullptr;
    QDoubleSpinBox* m_exposureSpin = nullptr;
    QDoubleSpinBox* m_contrastSpin = nullptr;
    QDoubleSpinBox* m_clipLimitSpin = nullptr;
    QComboBox* m_tileSizeCombo = nullptr;
    QDoubleSpinBox* m_percentileLowSpin = nullptr;
    QDoubleSpinBox* m_percentileHighSpin = nullptr;
    QRadioButton* m_luminanceOnlyRadio = nullptr;
    QRadioButton* m_allChannelsRadio = nullptr;

    QLabel* m_toneCaption = nullptr;
    QLabel* m_paletteCaption = nullptr;
    QLabel* m_exposureCaption = nullptr;
    QLabel* m_contrastCaption = nullptr;
    QLabel* m_clipCaption = nullptr;
    QLabel* m_tileCaption = nullptr;
    QLabel* m_windowCaption = nullptr;
    QLabel* m_windowToLabel = nullptr;
    QGroupBox* m_channelGroup = nullptr;
};
