# Qt Widget Atölyesi

C++ ve Qt 6 (`Qt6::Widgets`) kullanılarak geliştirilmiş, temel kapsayıcı ve değer kontrolü bileşenlerinin sinyal–slot mekanizmasıyla senkronize çalıştığı masaüstü arayüz uygulamasıdır.

## Uygulama Bölümleri

### 1. Kapsayıcılar Sekmesi
* **QGroupBox (`ayarGrubu`):** `checkable` ve `checked` özellikleri aktiftir; başlık onayı kaldırıldığında `toggled(bool)` sinyali üzerinden içerisindeki metin girişi (`QLineEdit`) ve onay kutusu (`QCheckBox`) toplu olarak devre dışı bırakılır.
* **QToolBox (`aracKutusu`):** *Profil*, *Görünüm* ve *Yardım* olmak üzere üç akordeon sayfasından oluşur; `currentChanged(int)` sinyali ile aktif bölüm adı alt etikete yazdırılır.
* **QStackedWidget (`sayfalar`):** *Tanıtım*, *Form* ve *Özet* sayfaları arasında `QComboBox` (`currentIndexChanged`) ve *Önceki / Sonraki* düğmeleri (`clicked`) ile geçiş sağlanır.

### 2. Değer Kontrolleri Sekmesi
* **Senkronize Giriş ve Göstergeler:** `QDial`, yatay/dikey `QScrollBar` ve `QSpinBox` bileşenlerinin `valueChanged(int)` sinyalleri ortak `degeriUygula(int)` işlevine bağlıdır; yapılan her değişiklik `QLCDNumber` ve `QProgressBar` üzerinde eşzamanlı güncellenir (`QSignalBlocker` ile döngüsel sinyal tetiklenmesi önlenir).
* **Zamanlayıcı ve Belirsiz Mod:** `QTimer` (`timeout` sinyali) ile ilerleme otomatik artırılır; `QCheckBox` (`toggled`) seçildiğinde `QProgressBar` aralığı `(0, 0)` yapılarak belirsiz ilerleme görünümüne geçilir.

### 3. Takvim Sekmesi
* **Çift Yönlü Tarih Eşitleme:** `QCalendarWidget` (`selectionChanged`) ve `QDateEdit` (`dateChanged`) bileşenleri birbirine bağlıdır; seçilen tarih `QLocale` ile Türkçe biçimlendirilerek gösterilir ve *Bugüne dön* düğmesiyle güncel tarihe sıfırlanır.

## Kurulum ve Çalıştırma
1. Projeyi **Qt Creator** ile açmak için `CMakeLists.txt` dosyasını seçin.
2. **Desktop Qt 6.3** veya üzeri bir kit ile **Configure Project** işlemini tamamlayın.
3. **Build** ve **Run** adımlarıyla uygulamayı çalıştırın.
