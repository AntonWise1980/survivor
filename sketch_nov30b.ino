/*
 * ============================================================================
 * DERS 1: C Dili Temelleri & Dijital I/O (Girdi/Çıktı) Yönetimi
 * Proje: Akıllı Trafik Işığı ve Yaya Geçidi Sistemi
 * ============================================================================
 */

// 1. ÖNİŞLEMCİ DİREKTİFLERİ (#define) & BELLEK OPTİMİZASYONU
// C dilde #define bir değişken DEĞİLDİR. Derleyici (compiler) kodu derlemeden önce
// koddaki kelimeleri arar ve doğrudan sayısal pini (10, 9, 8, 2) yerine yazar.
// KAZANÇ: 'int' gibi değişken tanımlamadığımız için Arduino'nun RAM belleğinden 0 bayt harcanır!
#define LED_KIRMIZI 10
#define LED_SARI    9
#define LED_YESIL   8
#define YAYA_BUTON  2

// 2. FONKSİYON PROTOTİPLERİ (Function Prototypes)
// C dilinde bir fonksiyonu çağırabilmek için derleyicinin o fonksiyonu önceden tanıması gerekir.
// Fonksiyonların asıl gövdeleri (kodları) loop()'un altında yer aldığı için en başa bu bildirimleri koyduk.
// Böylece derleyiciye: "Bu isimde, bu parametreleri alan fonksiyonlarım var; gövdeleri aşağıdadır" diyoruz.
void trafikIsiklariniAyarla(bool kirmizi, bool sari, bool yesil);
void yayaGecisSekansi();

void setup() {
  // Pinlerin Çalışma Modlarının Belirlenmesi (Çıkış - OUTPUT)
  // Pinler dış dünyaya 5V (HIGH) veya 0V (LOW) sinyali verecek şekilde ayarlanır.
  pinMode(LED_KIRMIZI, OUTPUT);
  pinMode(LED_SARI, OUTPUT);
  pinMode(LED_YESIL, OUTPUT);

  // ACTIVE-LOW & DAHİLİ PULL-UP DİRENCİ (INPUT_PULLUP)
  // Pin 2'yi dahili bir dirençle içten 5V hattına bağlarız.
  // - Butona BASILMADIĞINDA: Pin 2 yüksek voltajda durur (HIGH / 5V).
  // - Butona BASILDIĞINDA: Pin toprağa (GND) bağlanır ve voltaj düşer (LOW / 0V).
  // - UYARI (4 Bacaklı Buton): Buton 90 derece ters takılırsa pini sürekli GND'ye kısa devre eder!
  pinMode(YAYA_BUTON, INPUT_PULLUP);

  // Seri Monitör UART Haberleşmesi (9600 Baud Hızı)
  Serial.begin(9600);
  Serial.println("Sistem Baslatildi: 1. Asama Trafik Kontrolu");
}

void loop() {
  // MODÜLER C ÇAĞIRISI: Varsayılan Durum (Araçlara Yeşil Yansın)
  // Fonksiyona sırasıyla (Kırmızı=false, Sarı=false, Yeşil=true) C bool değerleri gönderiyoruz.
  trafikIsiklariniAyarla(LOW, LOW, HIGH);

  // KARAR ALGORİTMASI & ACTIVE-LOW KONTROLÜ (if Şartı)
  // Butona basıldığında pin seviyesi 0V'a (GND) düştüğü için '== LOW' kontrolü yapılır.
  if (digitalRead(YAYA_BUTON) == LOW) {
    Serial.println("Yaya Butonuna Basildi! Gecis Sekansi Basliyor...");
    
    // Yaya geçiş senaryosunu başlatan modüler C fonksiyonunun çağrılması
    yayaGecisSekansi(); 
  }
}

/* 
 * YARDIMCI C FONKSİYONU: LED Durumlarını Tek Noktadan Yönetir
 * - Parametreler (bool kirmizi, bool sari, bool yesil): Fonksiyona dışarıdan gelen 1-bitlik mantıksal verilerdir.
 * - Return Tipi (void): Bu fonksiyon işini yapar ancak ana koda geriye bir sayı/değer döndürmez.
 * - DONANIM NOTU (Diyot/LED Yönü): LED'lerin uzun bacağı (Anot/+) Pinlere, 
 *   kısa bacağı (Katot/-) 220 Ohm direnç üzerinden GND'ye bağlanmalıdır. Ters takılırsa elektriği tıkar!
 */
void trafikIsiklariniAyarla(bool kirmizi, bool sari, bool yesil) {
  digitalWrite(LED_KIRMIZI, kirmizi);
  digitalWrite(LED_SARI, sari);
  digitalWrite(LED_YESIL, yesil);
}

/*
 * ALGORİTMA FONKSİYONU: Yaya Geçiş Senaryosu (State Transitions)
 * Trafik akışının zamana dayılı sıralı mantık (Sequential Logic) ile yönetildiği yerdir.
 */
void yayaGecisSekansi() {
  // 1. Adım: Yeşil Söner, Sarı Yanar (Sürücülere Uyarı)
  trafikIsiklariniAyarla(LOW, HIGH, LOW);
  delay(3000); // 3 Saniye Sarı Işık Beklemesi

  // 2. Adım: Sarı Söner, Kırmızı Yanar (Araçlar Durur, Yayalar Geçer)
  trafikIsiklariniAyarla(HIGH, LOW, LOW);
  delay(5000); // 5 Saniye Yaya Geçiş Süresi

  // 3. Adım: Kırmızı Söner, Sarı Yanar (Kalkışa Hazırlık)
  trafikIsiklariniAyarla(LOW, HIGH, LOW);
  delay(2000); // 2 Saniye Hazırlık Beklemesi

  // Fonksiyon çalışmasını tamamlar ve C çalışma akışı ana loop() döngüsüne geri döner.
}