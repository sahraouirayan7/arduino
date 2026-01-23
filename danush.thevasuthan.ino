#include <DHT.h>

// ----- Configuration DHT -----
#define DHTPIN 2        // Pin numérique DATA
#define DHTTYPE DHT11   // Type de capteur
DHT dht(DHTPIN, DHTTYPE);

// ----- Configuration LDR -----
const int capteurLumiere = A0;   // Pin analogique
const float Rfixe = 10000.0;     // Résistance de 10 kΩ

void setup() {
  Serial.begin(9600);
  Serial.println("--- Station Meteo Initialisee ---");
  dht.begin();
}

void loop() {
  // 1. Lecture du capteur DHT
  float humidite = dht.readHumidity();
  float temperature = dht.readTemperature();

  // 2. Lecture du capteur LDR (Lumiere)
  int valADC = analogRead(capteurLumiere);
  float Vout = valADC * (5.0 / 1023.0);
  
  // Calcul de la résistance et des lux
  float Rldr = (Vout > 0.1) ? Rfixe * ((5.0 / Vout) - 1.0) : 1000000.0;
  float lux = (Rldr > 0) ? 2500.0 / Rldr : 0;

  // 3. Affichage sur le Moniteur Serie
  Serial.print("T: ");
  if (isnan(temperature)) Serial.print("Err"); else Serial.print(temperature);
  Serial.print("C | H: ");
  if (isnan(humidite)) Serial.print("Err"); else Serial.print(humidite);
  Serial.print("% | L: ");
  Serial.print(lux);
  Serial.println(" Lux");

  // On attend 2 secondes (important pour le DHT11)
  delay(2000);
}