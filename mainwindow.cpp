#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QAbstractSlider>
#include <QDate>
#include <QLocale>
#include <QSignalBlocker>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_zamanlayici(new QTimer(this))
{
    ui->setupUi(this);
    grupKutusunuHazirla();
    aracKutusunuHazirla();
    sayfalariHazirla();
    sekmeleriHazirla();
    takvimiHazirla();
    dialHazirla();
    kaydirmaCubuklariniHazirla();
    lcdHazirla();
    ilerlemeyiHazirla();
    ui->sayisalDeger->setRange(0, 100);
    connect(ui->sayisalDeger, &QSpinBox::valueChanged,
            this, &MainWindow::degeriUygula);
    degeriUygula(35);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::grupKutusunuHazirla()
{
    ui->ayarGrubu->setTitle("Kullanıcı ayarları");
    ui->ayarGrubu->setCheckable(true);
    ui->ayarGrubu->setChecked(true);
    connect(ui->ayarGrubu, &QGroupBox::toggled, this, [this](bool acik) {
        ui->grupDurumu->setText(acik ? "Grup etkin: içindeki alanlar kullanılabilir."
                                     : "Grup kapalı: içindeki alanlar devre dışı.");
    });
}

void MainWindow::aracKutusunuHazirla()
{
    ui->aracKutusu->setItemText(0, "1  Profil");
    ui->aracKutusu->setItemText(1, "2  Görünüm");
    ui->aracKutusu->setItemText(2, "3  Yardım");
    ui->aracKutusu->setCurrentIndex(0);
    connect(ui->aracKutusu, &QToolBox::currentChanged, this, [this](int sira) {
        ui->aracDurumu->setText("Açık bölüm: " + ui->aracKutusu->itemText(sira));
    });
}

void MainWindow::sayfalariHazirla()
{
    ui->sayfaSecimi->addItems({"Tanıtım", "Form", "Özet"});
    connect(ui->sayfaSecimi, &QComboBox::currentIndexChanged,
            this, &MainWindow::sayfayiGoster);
    connect(ui->oncekiSayfa, &QPushButton::clicked, this, [this] {
        sayfayiGoster(ui->sayfalar->currentIndex() - 1);
    });
    connect(ui->sonrakiSayfa, &QPushButton::clicked, this, [this] {
        sayfayiGoster(ui->sayfalar->currentIndex() + 1);
    });
    sayfayiGoster(0);
}

void MainWindow::sayfayiGoster(int sira)
{
    if (sira < 0 || sira >= ui->sayfalar->count())
        return;
    const QSignalBlocker engelle(ui->sayfaSecimi);
    ui->sayfaSecimi->setCurrentIndex(sira);
    ui->sayfalar->setCurrentIndex(sira);
    ui->sayfaDurumu->setText(QString("Sayfa %1 / %2")
                                 .arg(sira + 1).arg(ui->sayfalar->count()));
    ui->oncekiSayfa->setEnabled(sira > 0);
    ui->sonrakiSayfa->setEnabled(sira < ui->sayfalar->count() - 1);
}

void MainWindow::sekmeleriHazirla()
{
    ui->sekmeler->setTabPosition(QTabWidget::North);
    ui->sekmeler->setMovable(false);
    ui->sekmeler->setCurrentIndex(0);
    connect(ui->sekmeler, &QTabWidget::currentChanged, this, [this](int sira) {
        ui->sekmeDurumu->setText("Etkin sekme: " + ui->sekmeler->tabText(sira));
    });
}

void MainWindow::takvimiHazirla()
{
    const QDate bugun = QDate::currentDate();
    ui->takvim->setLocale(QLocale(QLocale::Turkish, QLocale::Turkey));
    ui->takvim->setDateRange(QDate(bugun.year() - 1, 1, 1),
                             QDate(bugun.year() + 1, 12, 31));
    ui->takvim->setFirstDayOfWeek(Qt::Monday);
    ui->takvim->setGridVisible(true);
    ui->takvim->setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
    ui->takvim->setSelectedDate(bugun);
    ui->tarihGirisi->setDateRange(ui->takvim->minimumDate(),
                                  ui->takvim->maximumDate());
    ui->tarihGirisi->setDisplayFormat("dd.MM.yyyy");
    ui->tarihGirisi->setCalendarPopup(true);
    connect(ui->takvim, &QCalendarWidget::selectionChanged,
            this, &MainWindow::tarihiGoster);
    connect(ui->tarihGirisi, &QDateEdit::dateChanged,
            ui->takvim, &QCalendarWidget::setSelectedDate);
    connect(ui->buguneDon, &QPushButton::clicked, this, [this] {
        ui->takvim->setSelectedDate(QDate::currentDate());
        ui->takvim->showSelectedDate();
    });
    tarihiGoster();
}

void MainWindow::tarihiGoster()
{
    const QDate secilen = ui->takvim->selectedDate();
    const QSignalBlocker engelle(ui->tarihGirisi);
    ui->tarihGirisi->setDate(secilen);
    ui->secilenTarih->setText(ui->takvim->locale()
                                  .toString(secilen, "dd MMMM yyyy dddd"));
    ui->tarihAraligi->setText("Seçim aralığı: "
                              + ui->takvim->minimumDate().toString("dd.MM.yyyy")
                              + " - "
                              + ui->takvim->maximumDate().toString("dd.MM.yyyy"));
}

void MainWindow::dialHazirla()
{
    ui->degerDugmesi->setRange(0, 100);
    ui->degerDugmesi->setSingleStep(1);
    ui->degerDugmesi->setPageStep(10);
    ui->degerDugmesi->setNotchesVisible(true);
    ui->degerDugmesi->setWrapping(false);
    ui->degerDugmesi->setTracking(true);
    connect(ui->degerDugmesi, &QDial::valueChanged, this, &MainWindow::degeriUygula);
}

void MainWindow::kaydirmaCubuklariniHazirla()
{
    ui->yatayCubuk->setOrientation(Qt::Horizontal);
    ui->dikeyCubuk->setOrientation(Qt::Vertical);
    ui->dikeyCubuk->setInvertedAppearance(true);
    for (QScrollBar *cubuk : {ui->yatayCubuk, ui->dikeyCubuk}) {
        cubuk->setRange(0, 100);
        cubuk->setSingleStep(1);
        cubuk->setPageStep(10);
        cubuk->setTracking(true);
        connect(cubuk, &QScrollBar::valueChanged, this, &MainWindow::degeriUygula);
    }
}

void MainWindow::lcdHazirla()
{
    ui->lcdDeger->setDigitCount(3);
    ui->lcdDeger->setMode(QLCDNumber::Dec);
    ui->lcdDeger->setSegmentStyle(QLCDNumber::Flat);
    ui->lcdDeger->display(35);
}

void MainWindow::ilerlemeyiHazirla()
{
    ui->ilerleme->setRange(0, 100);
    ui->ilerleme->setFormat("%p% tamamlandı");
    ui->ilerleme->setTextVisible(true);
    m_zamanlayici->setInterval(80);
    connect(m_zamanlayici, &QTimer::timeout, this, &MainWindow::ilerlemeAdimi);
    connect(ui->baslatDurdur, &QPushButton::clicked,
            this, &MainWindow::ilerlemeyiBaslatVeyaDurdur);
    connect(ui->sifirla, &QPushButton::clicked,
            this, &MainWindow::ilerlemeyiSifirla);
    connect(ui->belirsiz, &QCheckBox::toggled,
            this, &MainWindow::belirsizModuAyarla);
}

void MainWindow::degeriUygula(int deger)
{
    deger = qBound(0, deger, 100);
    const QSignalBlocker b1(ui->degerDugmesi), b2(ui->yatayCubuk);
    const QSignalBlocker b3(ui->dikeyCubuk), b4(ui->sayisalDeger);
    ui->degerDugmesi->setValue(deger);
    ui->yatayCubuk->setValue(deger);
    ui->dikeyCubuk->setValue(deger);
    ui->sayisalDeger->setValue(deger);
    ui->lcdDeger->display(deger);
    if (!ui->belirsiz->isChecked())
        ui->ilerleme->setValue(deger);
    ui->degerDurumu->setText(QString("Ortak değer: %1 / 100").arg(deger));
    if (deger == 100) {
        m_zamanlayici->stop();
        ui->baslatDurdur->setText("Başlat");
    }
}

void MainWindow::ilerlemeyiBaslatVeyaDurdur()
{
    if (m_zamanlayici->isActive()) {
        m_zamanlayici->stop();
        ui->baslatDurdur->setText("Devam et");
    } else {
        if (ui->sayisalDeger->value() == 100)
            degeriUygula(0);
        m_zamanlayici->start();
        ui->baslatDurdur->setText("Duraklat");
    }
}

void MainWindow::ilerlemeAdimi()
{
    degeriUygula(ui->sayisalDeger->value() + 1);
}

void MainWindow::belirsizModuAyarla(bool belirsiz)
{
    m_zamanlayici->stop();
    ui->baslatDurdur->setText("Başlat");
    ui->baslatDurdur->setEnabled(!belirsiz);
    ui->ilerleme->setRange(0, belirsiz ? 0 : 100);
    if (!belirsiz)
        ui->ilerleme->setValue(ui->sayisalDeger->value());
}

void MainWindow::ilerlemeyiSifirla()
{
    m_zamanlayici->stop();
    ui->belirsiz->setChecked(false);
    ui->baslatDurdur->setText("Başlat");
    degeriUygula(0);
}
