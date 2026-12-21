#pragma once

#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QDateTimeEdit>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QTextEdit>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <array>

struct PositionInputs {
    QString name;
    QDoubleSpinBox* rate = nullptr;
    QSpinBox* amplitude = nullptr;
    QDoubleSpinBox* beatError = nullptr;
};

struct ComputedStats {
    double avgRate = 0.0;
    double maxDelta = 0.0;
    double avgAmplitude = 0.0;
    double avgBeatError = 0.0;

    bool rateOk = false;
    bool deltaOk = false;
    bool ampOk = false;
    bool beatOk = false;
};

struct WorkshopSettings {
    QString sectionHeader = "SERVICED BY";
    QString company;
    QString technician;
    QString place;       // Used on the bottom-left "Place, Date" signature line
    QString address;
    QString contact;
    QString extra;       // e.g. Org.nr, website, certification
    bool prefillPlaceDate = true;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onSelectPhoto();
    void onClearPhoto();
    void onStandardChanged(int index);
    void recalculateStats();
    void onOpenSettings();
    void onGeneratePdf();

private:
    void loadWorkshopSettings();
    void saveWorkshopSettings() const;
    QString settingsFilePath() const;
    void updateTechnicianBadge();

    ComputedStats currentStats() const;
    QString buildAutoSummary(const ComputedStats& s) const;
    bool renderPdf(const QString& filePath);

    WorkshopSettings workshop_;
    QLabel* techStatusLabel_;

    // Header & Customer
    QDateEdit* reportDateEdit_;
    QLineEdit* customerEdit_;
    QLineEdit* headerWatchEdit_;
    QLineEdit* serialEdit_;
    QString photoPath_;
    QLabel* photoPreviewLabel_;

    // Technical Metadata
    QLineEdit* watchModelEdit_;
    QLineEdit* caliberEdit_;
    QComboBox* standardCombo_;
    QComboBox* beatCombo_;
    QDoubleSpinBox* liftAngleSpin_;
    QDateTimeEdit* testedDateTimeEdit_;
    QLineEdit* perPositionEdit_;
    QDoubleSpinBox* calibrationSpin_;

    // Editable Targets (populated by Standard preset, overridable)
    QDoubleSpinBox* targetRateSpin_;
    QDoubleSpinBox* targetDeltaSpin_;
    QSpinBox* targetMinAmpSpin_;
    QDoubleSpinBox* targetBeatSpin_;

    // 6 Positions (DU, DD, CU, CD, CL, CR)
    std::array<PositionInputs, 6> positions_;

    // Live Preview & Summary
    QLabel* liveStatsLabel_;
    QCheckBox* autoSummaryCheck_;
    QTextEdit* summaryEdit_;
};
