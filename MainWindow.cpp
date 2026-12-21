#include "MainWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QSettings>
#include <QStandardPaths>
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QPdfWriter>
#include <QPainter>
#include <QPageSize>
#include <QPageLayout>
#include <QLocale>
#include <algorithm>
#include <cmath>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QString("Watch Positional Timing Reporter v%1").arg(APP_VERSION));
    resize(900, 800);

    loadWorkshopSettings();

    auto* central = new QWidget(this);
    setCentralWidget(central);
    auto* mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(10);

    // --- 1. Customer & Watch + Photo ---
    auto* topRow = new QHBoxLayout();
    auto* custGroup = new QGroupBox("Customer && Watch Card", this);
    auto* custForm = new QFormLayout(custGroup);

    reportDateEdit_ = new QDateEdit(QDate::currentDate(), this);
    reportDateEdit_->setDisplayFormat("yyyy-MM-dd");
    reportDateEdit_->setCalendarPopup(true);

    customerEdit_ = new QLineEdit("Customer Name", this);
    headerWatchEdit_ = new QLineEdit("Watch Information", this);
    serialEdit_ = new QLineEdit("#SerialNo", this);

    custForm->addRow("Report Date:", reportDateEdit_);
    custForm->addRow("Customer:", customerEdit_);
    custForm->addRow("Card Watch Title:", headerWatchEdit_);
    custForm->addRow("Case Serial:", serialEdit_);
    topRow->addWidget(custGroup, 3);

    auto* photoGroup = new QGroupBox("Watch Photo (Optional)", this);
    auto* photoLayout = new QVBoxLayout(photoGroup);
    photoPreviewLabel_ = new QLabel("No photo selected", this);
    photoPreviewLabel_->setAlignment(Qt::AlignCenter);
    photoPreviewLabel_->setMinimumSize(150, 110);
    photoPreviewLabel_->setStyleSheet("border: 1px dashed #aaa; background: #fafafa; color: #666;");

    auto* photoBtnRow = new QHBoxLayout();
    auto* browseBtn = new QPushButton("Select Image...", this);
    auto* clearBtn = new QPushButton("Clear", this);
    connect(browseBtn, &QPushButton::clicked, this, &MainWindow::onSelectPhoto);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::onClearPhoto);
    photoBtnRow->addWidget(browseBtn);
    photoBtnRow->addWidget(clearBtn);

    photoLayout->addWidget(photoPreviewLabel_, 1);
    photoLayout->addLayout(photoBtnRow);
    topRow->addWidget(photoGroup, 2);
    mainLayout->addLayout(topRow);

    // --- 2. Technical Specifications & Target Thresholds ---
    auto* techGroup = new QGroupBox("Movement && Test Settings/Conditions", this);
    auto* techGrid = new QGridLayout(techGroup);

    watchModelEdit_ = new QLineEdit("Watch Model", this);
    caliberEdit_ = new QLineEdit("Movement Caliber", this);

    standardCombo_ = new QComboBox(this);
    standardCombo_->addItems({"New in Box", "Complete in Box", "Superb Quality", "Good quality", "Chronometer / High grade", "Vintage / Everyday", "Custom"});

    beatCombo_ = new QComboBox(this);
    beatCombo_->setEditable(true);
    beatCombo_->addItems({"18,000 bph", "19,800 bph", "21,600 bph", "25,200 bph", "28,800 bph", "36,000 bph"});

    liftAngleSpin_ = new QDoubleSpinBox(this);
    liftAngleSpin_->setRange(20.0, 75.0);
    liftAngleSpin_->setDecimals(1);
    liftAngleSpin_->setSuffix("°");
    liftAngleSpin_->setValue(52.0);

    testedDateTimeEdit_ = new QDateTimeEdit(QDateTime::currentDateTime(), this);
    testedDateTimeEdit_->setDisplayFormat("yyyy-MM-dd HH:mm");
    testedDateTimeEdit_->setCalendarPopup(true);

    perPositionEdit_ = new QLineEdit("15s settle + 30s measure", this);

    calibrationSpin_ = new QDoubleSpinBox(this);
    calibrationSpin_->setRange(-99.0, 99.0);
    calibrationSpin_->setDecimals(2);
    calibrationSpin_->setSuffix(" s/d");
    calibrationSpin_->setValue(0.03);

    techGrid->addWidget(new QLabel("Watch Model:"), 0, 0);        techGrid->addWidget(watchModelEdit_, 0, 1);
    techGrid->addWidget(new QLabel("Lift Angle:"), 0, 2);   techGrid->addWidget(liftAngleSpin_, 0, 3);
    techGrid->addWidget(new QLabel("Movement Caliber:"), 1, 0);      techGrid->addWidget(caliberEdit_, 1, 1);
    techGrid->addWidget(new QLabel("Tested Date:"), 1, 2);       techGrid->addWidget(testedDateTimeEdit_, 1, 3);
    techGrid->addWidget(new QLabel("Standard:"), 2, 0);     techGrid->addWidget(standardCombo_, 2, 1);
    techGrid->addWidget(new QLabel("Per position:"), 2, 2); techGrid->addWidget(perPositionEdit_, 2, 3);
    techGrid->addWidget(new QLabel("BPH:"), 3, 0);         techGrid->addWidget(beatCombo_, 3, 1);
    techGrid->addWidget(new QLabel("Calibration:"), 3, 2);  techGrid->addWidget(calibrationSpin_, 3, 3);

    // Target spinboxes row
    targetRateSpin_ = new QDoubleSpinBox(this);
    targetRateSpin_->setRange(1.0, 120.0); targetRateSpin_->setDecimals(1); targetRateSpin_->setPrefix("±"); targetRateSpin_->setSuffix(" s/d");

    targetDeltaSpin_ = new QDoubleSpinBox(this);
    targetDeltaSpin_->setRange(1.0, 120.0); targetDeltaSpin_->setDecimals(1); targetDeltaSpin_->setPrefix("< "); targetDeltaSpin_->setSuffix(" s/d");

    targetMinAmpSpin_ = new QSpinBox(this);
    targetMinAmpSpin_->setRange(100, 340); targetMinAmpSpin_->setPrefix("≥ "); targetMinAmpSpin_->setSuffix("°");

    targetBeatSpin_ = new QDoubleSpinBox(this);
    targetBeatSpin_->setRange(0.1, 5.0); targetBeatSpin_->setSingleStep(0.1); targetBeatSpin_->setDecimals(1); targetBeatSpin_->setPrefix("< "); targetBeatSpin_->setSuffix(" ms");

    auto* targetLayout = new QHBoxLayout();
    targetLayout->addWidget(new QLabel("<b>Targets:</b> Avg Rate"));
    targetLayout->addWidget(targetRateSpin_);
    targetLayout->addWidget(new QLabel("Max Positional Diff"));
    targetLayout->addWidget(targetDeltaSpin_);
    targetLayout->addWidget(new QLabel("Min Amplitude"));
    targetLayout->addWidget(targetMinAmpSpin_);
    targetLayout->addWidget(new QLabel("Max Beat Error"));
    targetLayout->addWidget(targetBeatSpin_);
    techGrid->addLayout(targetLayout, 4, 0, 1, 4);

    mainLayout->addWidget(techGroup);

    // --- 3. Positional Results Input Table ---
    auto* posGroup = new QGroupBox("Results by Position", this);
    auto* posGrid = new QGridLayout(posGroup);

    posGrid->addWidget(new QLabel("<b>Position</b>"), 0, 0);
    posGrid->addWidget(new QLabel("<b>Rate (s/d)</b>"), 0, 1);
    posGrid->addWidget(new QLabel("<b>Amplitude (°)</b>"), 0, 2);
    posGrid->addWidget(new QLabel("<b>Beat error (ms)</b>"), 0, 3);

    const QStringList posNames = {
        "Dial up (DU)", "Dial down (DD)", "Crown up (CU)",
        "Crown down (CD)", "Crown left (CL)", "Crown right (CR)"
    };
    const double defaultRates[6] = {-0.1, -0.2, -0.3, -0.4, -0.5, -0.6};
    const int defaultAmps[6]     = {295, 296, 297, 298, 299, 300};
    const double defaultBeats[6] = {0.1, 0.2, 0.3, 0.4, 0.5, 0.6};

    for (int i = 0; i < 6; ++i) {
        positions_[i].name = posNames[i];

        auto* rSpin = new QDoubleSpinBox(this);
        rSpin->setRange(-999.0, 999.0);
        rSpin->setDecimals(1);
        rSpin->setSingleStep(0.5);
        rSpin->setValue(defaultRates[i]);

        auto* aSpin = new QSpinBox(this);
        aSpin->setRange(50, 360);
        aSpin->setSuffix("°");
        aSpin->setValue(defaultAmps[i]);

        auto* bSpin = new QDoubleSpinBox(this);
        bSpin->setRange(0.0, 9.9);
        bSpin->setDecimals(1);
        bSpin->setSingleStep(0.1);
        bSpin->setValue(defaultBeats[i]);

        positions_[i].rate = rSpin;
        positions_[i].amplitude = aSpin;
        positions_[i].beatError = bSpin;

        posGrid->addWidget(new QLabel(posNames[i]), i + 1, 0);
        posGrid->addWidget(rSpin, i + 1, 1);
        posGrid->addWidget(aSpin, i + 1, 2);
        posGrid->addWidget(bSpin, i + 1, 3);

        connect(rSpin, &QDoubleSpinBox::valueChanged, this, &MainWindow::recalculateStats);
        connect(aSpin, &QSpinBox::valueChanged, this, &MainWindow::recalculateStats);
        connect(bSpin, &QDoubleSpinBox::valueChanged, this, &MainWindow::recalculateStats);
    }

    liveStatsLabel_ = new QLabel(this);
    liveStatsLabel_->setStyleSheet("padding: 6px; background: #8b8c8d; border-radius: 4px; font-weight: bold;");
    posGrid->addWidget(liveStatsLabel_, 7, 0, 1, 4);
    mainLayout->addWidget(posGroup);

    // --- 4. Summary Paragraph ---
    auto* sumGroup = new QGroupBox("Report Summary", this);
    auto* sumLayout = new QVBoxLayout(sumGroup);
    autoSummaryCheck_ = new QCheckBox("Auto-generate plain-English summary from measurements", this);
    autoSummaryCheck_->setChecked(true);
    summaryEdit_ = new QTextEdit(this);
    summaryEdit_->setMaximumHeight(75);
    summaryEdit_->setReadOnly(false);

    connect(autoSummaryCheck_, &QCheckBox::toggled, this, [this](bool checked) {
        summaryEdit_->setReadOnly(checked);
        if (checked) recalculateStats();
    });

    sumLayout->addWidget(autoSummaryCheck_);
    sumLayout->addWidget(summaryEdit_);
    mainLayout->addWidget(sumGroup);

    // --- 5. Bottom Bar (Settings on Left, Generate PDF on Right) ---
    auto* bottomBar = new QHBoxLayout();

    auto* settingsBtn = new QPushButton("Technician / Workshop Settings...", this);
    settingsBtn->setMinimumHeight(38);
    connect(settingsBtn, &QPushButton::clicked, this, &MainWindow::onOpenSettings);
    bottomBar->addWidget(settingsBtn);

    techStatusLabel_ = new QLabel(this);
    techStatusLabel_->setStyleSheet("color: #555; padding-left: 8px;");
    bottomBar->addWidget(techStatusLabel_);

    bottomBar->addStretch();

    auto* generateBtn = new QPushButton("Generate PDF Report...", this);
    generateBtn->setMinimumSize(210, 40);
    generateBtn->setStyleSheet(
        "QPushButton { background-color: #9e7328; color: white; font-weight: bold; padding: 8px 18px; border-radius: 5px; }"
        "QPushButton:hover { background-color: #855f1e; }"
    );
    connect(generateBtn, &QPushButton::clicked, this, &MainWindow::onGeneratePdf);
    bottomBar->addWidget(generateBtn);
    mainLayout->addLayout(bottomBar);

    // Wire target & preset signals
    connect(standardCombo_, &QComboBox::currentIndexChanged, this, &MainWindow::onStandardChanged);
    connect(targetRateSpin_, &QDoubleSpinBox::valueChanged, this, &MainWindow::recalculateStats);
    connect(targetDeltaSpin_, &QDoubleSpinBox::valueChanged, this, &MainWindow::recalculateStats);
    connect(targetMinAmpSpin_, &QSpinBox::valueChanged, this, &MainWindow::recalculateStats);
    connect(targetBeatSpin_, &QDoubleSpinBox::valueChanged, this, &MainWindow::recalculateStats);

    updateTechnicianBadge();
    onStandardChanged(0);
}

QString MainWindow::settingsFilePath() const {
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir().mkpath(configDir);
    return QDir(configDir).filePath("settings.ini");
}

void MainWindow::loadWorkshopSettings() {
    QSettings s(settingsFilePath(), QSettings::IniFormat);
    workshop_.sectionHeader    = s.value("workshop/sectionHeader", "SERVICED BY").toString();
    workshop_.company          = s.value("workshop/company", "").toString();
    workshop_.technician       = s.value("workshop/technician", "").toString();
    workshop_.place            = s.value("workshop/place", "").toString();
    workshop_.address          = s.value("workshop/address", "").toString();
    workshop_.contact          = s.value("workshop/contact", "").toString();
    workshop_.extra            = s.value("workshop/extra", "").toString();
    workshop_.prefillPlaceDate = s.value("workshop/prefillPlaceDate", true).toBool();
}

void MainWindow::saveWorkshopSettings() const {
    QSettings s(settingsFilePath(), QSettings::IniFormat);
    s.setValue("workshop/sectionHeader", workshop_.sectionHeader);
    s.setValue("workshop/company", workshop_.company);
    s.setValue("workshop/technician", workshop_.technician);
    s.setValue("workshop/place", workshop_.place);
    s.setValue("workshop/address", workshop_.address);
    s.setValue("workshop/contact", workshop_.contact);
    s.setValue("workshop/extra", workshop_.extra);
    s.setValue("workshop/prefillPlaceDate", workshop_.prefillPlaceDate);
    s.sync();
}

void MainWindow::updateTechnicianBadge() {
    QStringList parts;
    if (!workshop_.company.trimmed().isEmpty()) parts << workshop_.company.trimmed();
    if (!workshop_.technician.trimmed().isEmpty()) parts << workshop_.technician.trimmed();

    if (parts.isEmpty()) {
        techStatusLabel_->setText(QString("v%1  |  No technician/company configured yet").arg(APP_VERSION));
    } else {
        techStatusLabel_->setText(QString("v%1  |  Active: %2").arg(APP_VERSION, parts.join(" — ")));
    }
}

void MainWindow::onOpenSettings() {
    QDialog dlg(this);
    dlg.setWindowTitle("Technician & Workshop Settings");
    dlg.setMinimumWidth(460);

    auto* vbox = new QVBoxLayout(&dlg);

    auto* infoLbl = new QLabel(
        "These details appear on the top-right of the report card and under the signature line. "
        "Leave any optional field blank to hide it from the PDF.", &dlg);
    infoLbl->setWordWrap(true);
    infoLbl->setStyleSheet("color: #555; margin-bottom: 6px;");
    vbox->addWidget(infoLbl);

    auto* form = new QFormLayout();

    auto* headerEdit  = new QLineEdit(workshop_.sectionHeader, &dlg);
    headerEdit->setPlaceholderText("e.g. SERVICED BY or WATCHMAKER");

    auto* companyEdit = new QLineEdit(workshop_.company, &dlg);
    companyEdit->setPlaceholderText("Optional — e.g. Nordic Horology AS");

    auto* techEdit    = new QLineEdit(workshop_.technician, &dlg);
    techEdit->setPlaceholderText("e.g. John Doe");

    auto* placeEdit   = new QLineEdit(workshop_.place, &dlg);
    placeEdit->setPlaceholderText("City / town for signature line — e.g. Lincoln, Nebraska");

    auto* addrEdit    = new QLineEdit(workshop_.address, &dlg);
    addrEdit->setPlaceholderText("Optional — street address or country");

    auto* contactEdit = new QLineEdit(workshop_.contact, &dlg);
    contactEdit->setPlaceholderText("Optional — email, phone, or website");

    auto* extraEdit   = new QLineEdit(workshop_.extra, &dlg);
    extraEdit->setPlaceholderText("Optional — Org.nr / registration / notes");

    auto* prefillCheck = new QCheckBox("Pre-fill Place and Report Date above the bottom-left line", &dlg);
    prefillCheck->setChecked(workshop_.prefillPlaceDate);

    form->addRow("Card Header:", headerEdit);
    form->addRow("Company:", companyEdit);
    form->addRow("Technician Name:", techEdit);
    form->addRow("Place / City:", placeEdit);
    form->addRow("Address:", addrEdit);
    form->addRow("Contact:", contactEdit);
    form->addRow("Extra Line:", extraEdit);
    vbox->addLayout(form);
    vbox->addWidget(prefillCheck);

    auto* pathNote = new QLabel(QString("<small>Saved to: %1</small>").arg(settingsFilePath()), &dlg);
    pathNote->setStyleSheet("color: #777; margin-top: 6px;");
    pathNote->setTextInteractionFlags(Qt::TextSelectableByMouse);
    vbox->addWidget(pathNote);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dlg);
    connect(buttons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    vbox->addWidget(buttons);

    if (dlg.exec() == QDialog::Accepted) {
        QString hdr = headerEdit->text().trimmed();
        workshop_.sectionHeader    = hdr.isEmpty() ? "SERVICED BY" : hdr;
        workshop_.company          = companyEdit->text().trimmed();
        workshop_.technician       = techEdit->text().trimmed();
        workshop_.place            = placeEdit->text().trimmed();
        workshop_.address          = addrEdit->text().trimmed();
        workshop_.contact          = contactEdit->text().trimmed();
        workshop_.extra            = extraEdit->text().trimmed();
        workshop_.prefillPlaceDate = prefillCheck->isChecked();

        saveWorkshopSettings();
        updateTechnicianBadge();
    }
}

void MainWindow::onSelectPhoto() {
    QString file = QFileDialog::getOpenFileName(
        this, "Select Watch Photo", QString(),
        "Images (*.png *.jpg *.jpeg *.bmp *.webp)"
    );
    if (file.isEmpty()) return;

    QPixmap pix(file);
    if (pix.isNull()) {
        QMessageBox::warning(this, "Invalid Image", "Could not load the selected image file.");
        return;
    }
    photoPath_ = file;
    photoPreviewLabel_->setPixmap(pix.scaled(150, 110, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

void MainWindow::onClearPhoto() {
    photoPath_.clear();
    photoPreviewLabel_->setPixmap(QPixmap());
    photoPreviewLabel_->setText("No photo selected");
}

void MainWindow::onStandardChanged(int index) {
    if (index == 0) { // Good quality
        targetRateSpin_->setValue(10.0);
        targetDeltaSpin_->setValue(20.0);
        targetMinAmpSpin_->setValue(220);
        targetBeatSpin_->setValue(0.8);
    } else if (index == 1) { // Chronometer / High grade
        targetRateSpin_->setValue(5.0);
        targetDeltaSpin_->setValue(12.0);
        targetMinAmpSpin_->setValue(240);
        targetBeatSpin_->setValue(0.5);
    } else if (index == 2) { // Vintage / Everyday
        targetRateSpin_->setValue(20.0);
        targetDeltaSpin_->setValue(35.0);
        targetMinAmpSpin_->setValue(200);
        targetBeatSpin_->setValue(1.0);
    }
    recalculateStats();
}

ComputedStats MainWindow::currentStats() const {
    ComputedStats s;
    double sumRate = 0.0, sumAmp = 0.0, sumBeat = 0.0;
    double minRate = positions_[0].rate->value();
    double maxRate = positions_[0].rate->value();

    for (const auto& p : positions_) {
        double r = p.rate->value();
        sumRate += r;
        minRate = std::min(minRate, r);
        maxRate = std::max(maxRate, r);
        sumAmp += p.amplitude->value();
        sumBeat += p.beatError->value();
    }

    s.avgRate = sumRate / 6.0;
    s.maxDelta = maxRate - minRate;
    s.avgAmplitude = sumAmp / 6.0;
    s.avgBeatError = sumBeat / 6.0;

    s.rateOk  = std::abs(s.avgRate) <= targetRateSpin_->value() + 1e-6;
    s.deltaOk = s.maxDelta < targetDeltaSpin_->value();
    s.ampOk   = std::round(s.avgAmplitude) >= targetMinAmpSpin_->value();
    s.beatOk  = s.avgBeatError < targetBeatSpin_->value();
    return s;
}

QString MainWindow::buildAutoSummary(const ComputedStats& s) const {
    QString rateSentence;
    int roundedRate = static_cast<int>(std::round(std::abs(s.avgRate)));
    if (std::abs(s.avgRate) < 0.4) {
        rateSentence = "kept virtually exact time on average";
    } else if (s.avgRate > 0) {
        rateSentence = QString("gained about %1 %2 a day on average")
                           .arg(roundedRate)
                           .arg(roundedRate == 1 ? "second" : "seconds");
    } else {
        rateSentence = QString("lost about %1 %2 a day on average")
                           .arg(roundedRate)
                           .arg(roundedRate == 1 ? "second" : "seconds");
    }

    int roundedDelta = static_cast<int>(std::round(s.maxDelta));
    QString posPhrase = s.deltaOk ? "changes a little" : "varies noticeably";

    QString ampPhrase = s.ampOk ? "Its balance swings with healthy strength"
                                : "Its balance amplitude is a little lower than target";
    QString beatPhrase = s.beatOk ? "and it is well in beat."
                                  : "and shows slight beat error.";

    return QString("Measured on the bench in 6 positions, this watch %1. "
                   "Its timekeeping %2 depending on how it is resting (by about %3 seconds a day). "
                   "%4, %5")
        .arg(rateSentence, posPhrase)
        .arg(roundedDelta)
        .arg(ampPhrase, beatPhrase);
}

void MainWindow::recalculateStats() {
    ComputedStats s = currentStats();
    QString rateStr = QString("%1%2 s/d").arg(s.avgRate >= 0 ? "+" : "").arg(s.avgRate, 0, 'f', 1);

    liveStatsLabel_->setText(
        QString("Computed — Avg Rate: %1 (%2)   |   Pos. Diff: %3 s/d (%4)   |   Avg Amp: %5° (%6)   |   Avg Beat Err: %7 ms (%8)")
            .arg(rateStr, s.rateOk ? "OK" : "Check")
            .arg(s.maxDelta, 0, 'f', 1)
            .arg(s.deltaOk ? "OK" : "Check")
            .arg(std::round(s.avgAmplitude), 0, 'f', 0)
            .arg(s.ampOk ? "OK" : "Check")
            .arg(s.avgBeatError, 0, 'f', 1)
            .arg(s.beatOk ? "OK" : "Check")
    );

    if (autoSummaryCheck_->isChecked()) {
        summaryEdit_->setPlainText(buildAutoSummary(s));
    }
}

void MainWindow::onGeneratePdf() {
    QString cleanWatch = watchModelEdit_->text().trimmed().replace(" ", "_");
    if (cleanWatch.isEmpty()) cleanWatch = "Watch";
    QString defaultName = QString("TimingReport_%1_%2.pdf")
                              .arg(cleanWatch, reportDateEdit_->date().toString("yyyy-MM-dd"));

    QString filePath = QFileDialog::getSaveFileName(
        this, "Save Positional Timing Report", defaultName, "PDF Documents (*.pdf)"
    );
    if (filePath.isEmpty()) return;
    if (!filePath.endsWith(".pdf", Qt::CaseInsensitive)) {
        filePath += ".pdf";
    }

    if (renderPdf(filePath)) {
        QMessageBox::information(this, "PDF Saved",
                                 QString("Timing report saved successfully to:\n%1").arg(filePath));
    } else {
        QMessageBox::critical(this, "Export Failed",
                              "Could not write to the selected PDF file. Ensure it is not open in another viewer.");
    }
}

bool MainWindow::renderPdf(const QString& filePath) {
    QPdfWriter writer(filePath);
    writer.setPageSize(QPageSize(QPageSize::A4));
    writer.setResolution(300); // 300 DPI -> A4 is 2480 x 3508 px
    writer.setPageMargins(QMarginsF(0, 0, 0, 0));

    QPainter p(&writer);
    if (!p.isActive()) return false;
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::TextAntialiasing, true);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);

    const int W = writer.width();
    const int H = writer.height();
    const int marginX = 165;
    const int contentW = W - 2 * marginX;

    // Color Palette
    const QColor colTextDark("#1f1f1f");
    const QColor colMuted("#686c73");
    const QColor colGold("#a87d2d");
    const QColor colBorder("#dcdcdc");
    const QColor colGreen("#2e8555");
    const QColor colAmber("#b76e00");
    const QColor colTableHeader("#eaedf0");
    const QColor colTableAlt("#f7f9fa");

    const QString fontFamily = "Arial";
    QFont fTitle(fontFamily, 22, QFont::Bold);
    QFont fSection(fontFamily, 8, QFont::Bold);
    fSection.setLetterSpacing(QFont::AbsoluteSpacing, 1.2);
    QFont fLabel(fontFamily, 9, QFont::Normal);
    QFont fValBold(fontFamily, 9, QFont::Bold);
    QFont fValReg(fontFamily, 9, QFont::Normal);
    QFont fSummary(fontFamily, 11, QFont::Normal);
    QFont fDisclaimer(fontFamily, 8, QFont::Normal);
    QFont fMetricVal(fontFamily, 10, QFont::Bold);

    int y = 160;

    // --- Title & Date ---
    p.setFont(fTitle);
    p.setPen(colTextDark);
    p.drawText(QRect(marginX, y, contentW * 2 / 3, 110), Qt::AlignLeft | Qt::AlignVCenter, "Positional Timing Report");

    p.setFont(fLabel);
    p.setPen(colMuted);
    QString dateStr = QLocale::c().toString(reportDateEdit_->date(), "MMMM d, yyyy");
    p.drawText(QRect(marginX, y, contentW, 90), Qt::AlignRight | Qt::AlignTop, dateStr);

    y += 135;
    // Gold Horizontal Rule
    p.setPen(QPen(colGold, 4));
    p.drawLine(marginX, y, marginX + contentW, y);
    y += 32;

    // --- Customer & Watch + Watchmaker Info Card ---
    // Collect non-empty technician/workshop lines first so card height adapts cleanly
    QStringList workshopLines;
    if (!workshop_.company.isEmpty())    workshopLines << workshop_.company;
    if (!workshop_.technician.isEmpty()) {
        // If both Company and Technician are set, prefix or display cleanly
        workshopLines << (workshop_.company.isEmpty()
                              ? workshop_.technician
                              : QString("Tech: %1").arg(workshop_.technician));
    }
    if (!workshop_.address.isEmpty())    workshopLines << workshop_.address;
    if (!workshop_.contact.isEmpty())    workshopLines << workshop_.contact;
    if (!workshop_.extra.isEmpty())      workshopLines << workshop_.extra;

    const int cardH = std::max(440, 150 + static_cast<int>(workshopLines.size()) * 58);
    QRect cardRect(marginX, y, contentW, cardH);
    p.setPen(QPen(colBorder, 2));
    p.setBrush(Qt::white);
    p.drawRect(cardRect);

    const int cardPad = 45;

    QPixmap watchPix;
    if (!photoPath_.isEmpty()) {
        watchPix.load(photoPath_);
    }
    const bool hasPhoto = !watchPix.isNull();
    const int photoAreaW = hasPhoto ? 520 : 0;

    // Left Side: CUSTOMER & WATCH
    int cy = y + cardPad;
    p.setFont(fSection);
    p.setPen(colGold);
    p.drawText(marginX + cardPad, cy + 28, "CUSTOMER & WATCH");
    cy += 70;

    const int labelColW = 250;
    const int leftValW = hasPhoto ? 560 : 780;
    auto drawCardRow = [&](const QString& lbl, const QString& val) {
        p.setFont(fLabel);
        p.setPen(colMuted);
        p.drawText(QRect(marginX + cardPad, cy, labelColW, 55), Qt::AlignLeft | Qt::AlignVCenter, lbl);
        p.setFont(fValBold);
        p.setPen(colTextDark);
        p.drawText(QRect(marginX + cardPad + labelColW, cy, leftValW, 55), Qt::AlignLeft | Qt::AlignVCenter, val);
        cy += 68;
    };

    drawCardRow("Customer", customerEdit_->text());
    drawCardRow("Watch", headerWatchEdit_->text());
    drawCardRow("Case serial", serialEdit_->text());

    // Right Side (or left of photo if present): SERVICED BY (Right-Aligned)
    if (!workshopLines.isEmpty()) {
        int infoRightEdge = marginX + contentW - cardPad - (hasPhoto ? (photoAreaW + 35) : 0);
        int infoBoxW = hasPhoto ? 680 : 880;
        int infoLeftX = infoRightEdge - infoBoxW;

        int wy = y + cardPad;
        p.setFont(fSection);
        p.setPen(colGold);
        p.drawText(QRect(infoLeftX, wy, infoBoxW, 36), Qt::AlignRight | Qt::AlignVCenter,
                   workshop_.sectionHeader.toUpper());
        wy += 68;

        for (int i = 0; i < workshopLines.size(); ++i) {
            const bool isPrimary = (i == 0);
            p.setFont(isPrimary ? fValBold : fValReg);
            p.setPen(isPrimary ? colTextDark : colMuted);
            p.drawText(QRect(infoLeftX, wy, infoBoxW, 52), Qt::AlignRight | Qt::AlignVCenter, workshopLines[i]);
            wy += 56;
        }
    }

    // Optional Watch Image on Far Right of Card
    if (hasPhoto) {
        int divX = marginX + contentW - cardPad - photoAreaW - 15;
        p.setPen(QPen(QColor("#eceef0"), 2));
        p.drawLine(divX, y + 32, divX, y + cardH - 32);

        QRect imgBox(marginX + contentW - cardPad - photoAreaW + 10, y + 28, photoAreaW - 10, cardH - 56);
        QPixmap scaled = watchPix.scaled(imgBox.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        int ix = imgBox.x() + (imgBox.width() - scaled.width()) / 2;
        int iy = imgBox.y() + (imgBox.height() - scaled.height()) / 2;
        p.drawPixmap(ix, iy, scaled);
    }

    y += cardH + 55;

    // --- 2-Column Metadata Grid ---
    int col1X = marginX;
    int col2X = marginX + contentW / 2 + 20;
    int metaLabelW = 340;
    int metaValW = contentW / 2 - metaLabelW - 30;

    auto drawMetaRow = [&](const QString& l1, const QString& v1, const QString& l2, const QString& v2) {
        p.setFont(fLabel); p.setPen(colMuted);
        p.drawText(QRect(col1X, y, metaLabelW, 55), Qt::AlignLeft | Qt::AlignVCenter, l1);
        p.drawText(QRect(col2X, y, metaLabelW, 55), Qt::AlignLeft | Qt::AlignVCenter, l2);

        p.setFont(fValReg); p.setPen(colTextDark);
        p.drawText(QRect(col1X + metaLabelW, y, metaValW, 55), Qt::AlignLeft | Qt::AlignVCenter, v1);
        p.drawText(QRect(col2X + metaLabelW, y, metaValW, 55), Qt::AlignLeft | Qt::AlignVCenter, v2);
        y += 65;
    };

    QString calStr = QString("%1%2 s/d")
                         .arg(calibrationSpin_->value() >= 0 ? "+" : "")
                         .arg(calibrationSpin_->value(), 0, 'f', 2);

    drawMetaRow("Watch Model", watchModelEdit_->text(),
                "Lift Angle", QString("%1°").arg(liftAngleSpin_->value(), 0, 'f', (std::fmod(liftAngleSpin_->value(), 1.0) == 0.0 ? 0 : 1)));
    drawMetaRow("Movement Caliber", caliberEdit_->text(),
                "Tested Date", testedDateTimeEdit_->dateTime().toString("yyyy-MM-dd HH:mm"));
    drawMetaRow("Standard", standardCombo_->currentText(),
                "Per Position", perPositionEdit_->text());
    drawMetaRow("BPH", beatCombo_->currentText(),
                "Calibration", calStr);

    y += 45;

    // --- Summary Section ---
    p.setFont(fSection);
    p.setPen(colGold);
    p.drawText(marginX, y + 28, "REPORT SUMMARY");
    y += 48;

    p.setFont(fSummary);
    p.setPen(colTextDark);
    QRect sumRect = p.boundingRect(QRect(marginX, y, contentW, 400), Qt::TextWordWrap, summaryEdit_->toPlainText());
    p.drawText(QRect(marginX, y, contentW, sumRect.height() + 20), Qt::TextWordWrap, summaryEdit_->toPlainText());
    y += sumRect.height() + 32;

    QString disclaimer = "The readings stated in this report, are readings taken in normal household temperatures and conditions. Please be adviced that temperature, "
                         "state of the mainspring wind and how the watch is worn, may all affect the watch's timekeeping abilities.";
    p.setFont(fDisclaimer);
    p.setPen(colMuted);
    QRect discRect = p.boundingRect(QRect(marginX, y, contentW, 250), Qt::TextWordWrap, disclaimer);
    p.drawText(QRect(marginX, y, contentW, discRect.height() + 15), Qt::TextWordWrap, disclaimer);
    y += discRect.height() + 52;

    // --- 4 Target Indicator Rows ---
    ComputedStats stats = currentStats();
    auto drawTargetRow = [&](const QString& label, const QString& val, bool ok, const QString& targetDesc) {
        QColor statusCol = ok ? colGreen : colAmber;
        p.setPen(Qt::NoPen);
        p.setBrush(statusCol);
        p.drawEllipse(QPoint(marginX + 18, y + 28), 16, 16);

        p.setFont(fValReg);
        p.setPen(colMuted);
        p.drawText(QRect(marginX + 60, y, 720, 56), Qt::AlignLeft | Qt::AlignVCenter, label);

        p.setFont(fMetricVal);
        p.setPen(colTextDark);
        p.drawText(QRect(marginX + 790, y, 320, 56), Qt::AlignLeft | Qt::AlignVCenter, val);

        p.setFont(fValBold);
        p.setPen(statusCol);
        p.drawText(QRect(marginX + 1180, y, 380, 56), Qt::AlignLeft | Qt::AlignVCenter, ok ? "Within target" : "Outside target");

        p.setFont(fLabel);
        p.setPen(colMuted);
        p.drawText(QRect(marginX + 1590, y, 550, 56), Qt::AlignLeft | Qt::AlignVCenter, targetDesc);

        y += 74;
    };

    QString avgRateText = QString("%1%2 s/d").arg(stats.avgRate >= 0 ? "+" : "").arg(stats.avgRate, 0, 'f', 1);
    drawTargetRow("Average rate", avgRateText, stats.rateOk,
                  QString("target within ±%1 s/d").arg(targetRateSpin_->value(), 0, 'f', 0));
    drawTargetRow("Difference between positions", QString("%1 s/d").arg(stats.maxDelta, 0, 'f', 1), stats.deltaOk,
                  QString("target under %1 s/d").arg(targetDeltaSpin_->value(), 0, 'f', 0));
    drawTargetRow("Average amplitude", QString("%1°").arg(std::round(stats.avgAmplitude), 0, 'f', 0), stats.ampOk,
                  QString("target %1° or more").arg(targetMinAmpSpin_->value()));
    drawTargetRow("Average beat error", QString("%1 ms").arg(stats.avgBeatError, 0, 'f', 1), stats.beatOk,
                  QString("target under %1 ms").arg(targetBeatSpin_->value(), 0, 'f', 1));

    y += 45;

    // --- Results by Position Table ---
    p.setFont(fSection);
    p.setPen(colGold);
    p.drawText(marginX, y + 28, "RESULTS BY WATCH-POSITION");
    y += 46;

    const int rowH = 70;
    const int cPosW = 880;
    const int cRateW = 420;
    const int cAmpW = 420;
    const int cBeatW = contentW - cPosW - cRateW - cAmpW;

    p.setPen(Qt::NoPen);
    p.setBrush(colTableHeader);
    p.drawRect(marginX, y, contentW, rowH);

    QFont fTblHead(fontFamily, 8, QFont::Bold);
    p.setFont(fTblHead);
    p.setPen(colMuted);
    p.drawText(QRect(marginX + 25, y, cPosW - 25, rowH), Qt::AlignLeft | Qt::AlignVCenter, "Position");
    p.drawText(QRect(marginX + cPosW, y, cRateW, rowH), Qt::AlignCenter, "Rate (s/d)");
    p.drawText(QRect(marginX + cPosW + cRateW, y, cAmpW, rowH), Qt::AlignCenter, "Amplitude");
    p.drawText(QRect(marginX + cPosW + cRateW + cAmpW, y, cBeatW, rowH), Qt::AlignCenter, "Beat error (ms)");
    y += rowH;

    for (int i = 0; i < 6; ++i) {
        p.setPen(Qt::NoPen);
        p.setBrush(i % 2 == 1 ? colTableAlt : Qt::white);
        p.drawRect(marginX, y, contentW, rowH);

        double r = positions_[i].rate->value();
        QString rStr = QString("%1%2").arg(r > 0 ? "+" : "").arg(r, 0, 'f', 1);
        QString aStr = QString("%1°").arg(positions_[i].amplitude->value());
        QString bStr = QString("%1").arg(positions_[i].beatError->value(), 0, 'f', 1);

        p.setFont(fValReg);
        p.setPen(colTextDark);
        p.drawText(QRect(marginX + 25, y, cPosW - 25, rowH), Qt::AlignLeft | Qt::AlignVCenter, positions_[i].name);
        p.drawText(QRect(marginX + cPosW, y, cRateW, rowH), Qt::AlignCenter, rStr);
        p.drawText(QRect(marginX + cPosW + cRateW, y, cAmpW, rowH), Qt::AlignCenter, aStr);
        p.drawText(QRect(marginX + cPosW + cRateW + cAmpW, y, cBeatW, rowH), Qt::AlignCenter, bStr);

        p.setPen(QPen(QColor("#eceef0"), 2));
        p.drawLine(marginX, y + rowH, marginX + contentW, y + rowH);
        y += rowH;
    }

    // --- Bottom Place/Date (Left) & Signature (Right) ---
    const int sigLineY = std::max(y + 185, H - 225);
    const int lineW = 820;

    // 1. Bottom-Left: Place & Date Line
    if (workshop_.prefillPlaceDate) {
        QString placeDateText = workshop_.place.isEmpty()
                                    ? dateStr
                                    : QString("%1, %2").arg(workshop_.place, dateStr);
        p.setFont(fValReg);
        p.setPen(colTextDark);
        p.drawText(QRect(marginX, sigLineY - 62, lineW, 50), Qt::AlignLeft | Qt::AlignBottom, placeDateText);
    }

    p.setPen(QPen(colTextDark, 3));
    p.drawLine(marginX, sigLineY, marginX + lineW, sigLineY);

    p.setFont(fDisclaimer);
    p.setPen(colMuted);
    p.drawText(QRect(marginX, sigLineY + 14, lineW, 45), Qt::AlignLeft | Qt::AlignTop, "Place / Date");

    // 2. Bottom-Right: Signature Line
    const int sigLeftX = marginX + contentW - lineW;
    p.setPen(QPen(colTextDark, 3));
    p.drawLine(sigLeftX, sigLineY, sigLeftX + lineW, sigLineY);

    QString signerName = !workshop_.technician.isEmpty() ? workshop_.technician : workshop_.company;
    QString sigCaption = signerName.isEmpty()
                             ? QString("Technician / Watchmaker signature")
                             : QString("Signature — %1").arg(signerName);

    p.setFont(fDisclaimer);
    p.setPen(colMuted);
    p.drawText(QRect(sigLeftX, sigLineY + 14, lineW, 45), Qt::AlignRight | Qt::AlignTop, sigCaption);

    p.end();
    return true;
}
