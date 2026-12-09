#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <TimeLib.h>
#include <Timezone.h>
#include "secrets.h"

static_assert(impulsesPerKWh > 0, "impulsesPerKWh must be greater than zero");

// Skapa en webbserverinstans
ESP8266WebServer server(80);

//NTP klient:
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP);

//TidsZon
time_t swedishtime, utc;
TimeChangeRule *tcr;
TimeChangeRule myDST = {"EDT", Last, Sun, Mar, 2, 120};    // Sommartid (Daylight saving time)
TimeChangeRule mySTD = {"EST", Last, Sun, Oct, 2, 60};     // Vintertid (standard time)


// Titel för webbplatsen
String hemsidaTabNamn = "El-Förbrukning";
String title = "Förbrukning";
String mDnsName = "energi"; // mDNS namn för att nå servern enkelt

const int inputPin = 2;  // Digital pin för att läsa signalen
unsigned long lastTime = 0;  // Tid för senaste signaländringen
unsigned long currentTime = 0;  // Tid för nuvarande signaländring
float frequency = 0;  // Frekvens i Hz
unsigned long totalRisesPerHour = 0;  // Antal signaländringar per timme
float kilowatts = 0;  // Aktuell effekt i kW
const int dataPointUpdateFrequency = 1; //Hur långt imellan utläsning av datapunkt för diagram
static unsigned long lastUpdateTime = 0;

// Struct för lagring av datan
struct DataPoint {
  float kilowatts;
  String timestamp;
};

const int maxDataPoints = 60;
DataPoint dataPoints[maxDataPoints];
int dataPointIndex = -1; //Start at -1 to for better logic

// Function prototypes
void sendDataHistory();
void addDataPoint(float kilowatts);

void setup() {
  pinMode(inputPin, INPUT);
  Serial.begin(9600);
  delay(1000);

  // Starta Wi-Fi
  WiFi.begin(ssid, password);
  Serial.println("\nAnsluter till Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nAnsluten till Wi-Fi");
  Serial.print("IP-adress: ");
  Serial.println(WiFi.localIP());

  initWebPage();

  if (!MDNS.begin(mDnsName)) {
    Serial.println("Fel vid inställning av MDNS-tjänsten!");
  }
  Serial.println("MDNS-tjänsten startad");
  MDNS.addService("http", "tcp", 80);

}

void initWebPage() {
  server.on("/", []() {
    String page = R"rawliteral(
<!DOCTYPE html>
<html lang="sv">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>)rawliteral" + hemsidaTabNamn + R"rawliteral(</title>
  <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
  <script>
    function displayCurrentConsumption() {
      fetch('data.txt')
        .then(response => response.text())
        .then(data => {
          document.querySelector('.consumption').innerText = data + ' kW';
        })
        .catch(error => console.error('Fel vid hämtning av förbrukning:', error));
    }

    let chart;
    function fetchConsumption() {
      fetch('dataHistory')
        .then(response => response.json())
        .then(data => {
          const filteredData = data.filter(point => point.timestamp.length > 0);
          const labels = filteredData.map(point => point.timestamp);
          const values = filteredData.map(point => point.kilowatts);

          if (!chart) {
            const ctx = document.getElementById('consumptionChart').getContext('2d');
            chart = new Chart(ctx, {
              type: 'line',
              data: {
                labels: labels,
                datasets: [{
                  label: 'kW',
                  data: values,
                  fill: false,
                  borderColor: 'rgb(75, 192, 192)',
                  tension: 0.1
                }]
              },
              options: {
                scales: {
                  x: {
                    display: true,
                    title: {
                      display: true,
                      text: 'Tid'
                    }
                  },
                  y: {
                    display: true,
                    title: {
                      display: true,
                      text: 'Kilowatt'
                    }
                  }
                }
              }
            });
          } else {
            chart.data.labels = labels;
            chart.data.datasets[0].data = values;
            chart.update();
          }

          
        })
        .catch(error => console.error('Fel vid hämtning av förbrukning:', error));
    }

    setInterval(displayCurrentConsumption, 1000);
    setInterval(fetchConsumption, 1000);
  </script>
  <style>
    body {
      display: flex;
      flex-direction: column;
      justify-content: center;
      align-items: center;
      height: 100vh;
      margin: 0;
      text-align: center;
    }
    .consumption {
      font-size: 40px;
      font-weight: bold;
    }
    h1 {
      font-size: 2em;
    }
  </style>
</head>
<body>
  <h1>)rawliteral" + title + R"rawliteral(</h1>
  <div>
    <span class="consumption">Laddar...</span>  <!-- Visar förbrukning i realtid -->
  </div>
  <div>
    <canvas id="consumptionChart" width="400" height="200"></canvas>
  </div>
</body>
</html>
    )rawliteral";
    server.send(200, "text/html", page);
  });

  server.on("/dataHistory", sendDataHistory);

  server.on("/data.txt", []() {
    String response = String(kilowatts);  // Skapa svar med kilowattvärde
    server.send(200, "text/plain", response);  // Skicka tillbaka förbrukningsdata
  });

  server.begin();
  Serial.println("Webbservern startad!");
}

String appendLeadingZero(String label){
  return "0" + label;
}

void addDataPoint(float kilowatts, String time) {
  if((dataPointIndex + 1) < maxDataPoints){
    dataPointIndex = dataPointIndex + 1;
  }  
  else{
    for(int i = 1; i < maxDataPoints; i++){
      dataPoints[i - 1] = dataPoints[i];
    }
  }

  dataPoints[dataPointIndex].kilowatts = kilowatts;
  dataPoints[dataPointIndex].timestamp = time;
}

void sendDataHistory() {
  String json = "[";
  for (int i = 0; i < maxDataPoints; i++) {
    if (i > 0) json += ",";
    json += "{\"kilowatts\":";
    json += dataPoints[i].kilowatts;
    json += ",\"timestamp\":";
    json += "\"" + dataPoints[i].timestamp + "\"";
    json += "}";
  }
  json += "]";
  server.send(200, "application/json", json);
}

String getCurrentTime(){
    Timezone myTZ(myDST, mySTD);
    utc = timeClient.getEpochTime();	//current time from the Time Library
    swedishtime = myTZ.toLocal(utc);
    String currentHour = String(hour(swedishtime));
    String currentMinute = String(minute(swedishtime));
    while(currentHour.length() < 2){
      currentHour = appendLeadingZero(currentHour);
    }
    while(currentMinute.length() < 2){
      currentMinute = appendLeadingZero(currentMinute);
    }
    return currentHour + ":" + currentMinute;
}

void loop() {
  server.handleClient();
  MDNS.update();
  timeClient.update();
  static int lastState = LOW;
  int currentState = digitalRead(inputPin);

  if (lastState == LOW && currentState == HIGH) {
    currentTime = micros();

    if (lastTime != 0) {
      unsigned long period = currentTime - lastTime;
      frequency = 1000000.0 / period;
      totalRisesPerHour = frequency * 3600;
      kilowatts = totalRisesPerHour / static_cast<float>(impulsesPerKWh);

      Serial.print("Frekvens: ");
      Serial.print(frequency);
      Serial.println(" Hz");

      Serial.print("Kilowatt: ");
      Serial.println(kilowatts);
    }

    lastTime = currentTime;
  }

  lastState = currentState;

  
  if (millis() - lastUpdateTime >= 60000 * dataPointUpdateFrequency) {  
    Serial.print("Added datapoint: ");
    Serial.print("Kilowatt: ");
    Serial.print(kilowatts);
    Serial.print(" Time: ");
    String currentTime = getCurrentTime();
    Serial.println(currentTime);
    addDataPoint(kilowatts, currentTime);
    lastUpdateTime = millis();


  }
}




