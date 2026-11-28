#pragma once
#include <QMainWindow>

class QTimer;
namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    void grupKutusunuHazirla();
    void aracKutusunuHazirla();
    void sayfalariHazirla();
    void sekmeleriHazirla();
    void takvimiHazirla();
    void dialHazirla();
    void kaydirmaCubuklariniHazirla();
    void lcdHazirla();
    void ilerlemeyiHazirla();
    void sayfayiGoster(int sira);
    void tarihiGoster();
    void degeriUygula(int deger);
    void ilerlemeyiBaslatVeyaDurdur();
    void ilerlemeAdimi();
    void belirsizModuAyarla(bool belirsiz);
    void ilerlemeyiSifirla();

    Ui::MainWindow *ui;
    QTimer *m_zamanlayici;
};
