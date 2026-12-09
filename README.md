# Elmätaravläsare

Läser elmätarens pulslampa med en ljussensor och visar uppskattad aktuell effekt i **kW** i webbläsaren.

## Förutsättningar

- Windows-dator med [Arduino IDE 2](https://www.arduino.cc/en/software) och en webbläsare.
- D1 mini med ESP8266, USB-datakabel och tre kopplingskablar.
- [LDR-sensormodul](https://www.oceanlabz.in/interface-ldr-sensor-module-with-arduino/) för 3,3–5 V med digital utgång och justerbar ljusgräns.
- Wi-Fi på **2,4 GHz** och internetåtkomst för klockan och diagrammet.

## 1. Hämta projektet

### Alternativ A: Ladda ned ZIP

1. Öppna [projektet på GitHub](https://github.com/bujmar-3/elmataravlasare).
2. Välj **Code → Download ZIP**.
3. Högerklicka på ZIP-filen i Utforskaren och välj **Extrahera alla**.
4. Byt namn på den uppackade projektmappen från `elmataravlasare-main` till **`Energi_Web_Diagram`**.

### Alternativ B: Klona med Git

1. Installera [Git for Windows](https://git-scm.com/install/windows).
2. Öppna Git Bash i mappen där projektet ska sparas och kör:

```bash
git clone https://github.com/bujmar-3/elmataravlasare.git Energi_Web_Diagram
```

Öppna **`Energi_Web_Diagram.ino`** i Arduino IDE. Filen ska ligga i mappen **`Energi_Web_Diagram`**.

## 2. Installera Generic ESP8266 Module

1. Öppna **File → Preferences** i Arduino IDE.
2. Lägg till följande adress under **Additional Boards Manager URLs** och klicka på **OK**:

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
```

3. Öppna **Tools → Board → Boards Manager**.
4. Sök efter **esp8266** och installera **esp8266 by ESP8266 Community**.
5. Välj **Tools → Board → esp8266 → Generic ESP8266 Module**.

## 3. Installera bibliotek

Öppna **Tools → Manage Libraries** och installera:

| Bibliotek | Utvecklare |
| --- | --- |
| NTPClient | Fabrice Weinberg |
| Time | Michael Margolis / Paul Stoffregen |
| Timezone | Jack Christensen |

## 4. Ange Wi-Fi-namn och lösenord

1. Kopiera **`secrets.example.h`** till **`secrets.h`** i projektmappen.
2. Öppna `secrets.h` och ersätt Wi-Fi-uppgifterna mellan citattecknen:

```cpp
const char* ssid = "MittWifi";
const char* password = "MittWifiLosenord";
```

3. Behåll resten av filen och spara. Kontrollera att filnamnet är `secrets.h`, inte `secrets.h.txt`.

Ladda upp programmet igen efter varje ändring av uppgifterna. `secrets.h` är undantagen från Git och ska inte delas.

## 5. Kontrollera elmätarens impulstal

**imp** betyder impulser, alltså blinkningar. **1000 imp/kWh** betyder 1000 blinkningar per förbrukad kilowattimme. Programmet använder impulstalet och tiden mellan blinkningarna för att beräkna aktuell effekt i kW.

1. Läs märkningen vid elmätarens pulslampa, exempelvis **1000 imp/kWh**.
2. Öppna **`secrets.h`** och sätt `impulsesPerKWh` till samma tal:

```cpp
const unsigned long impulsesPerKWh = 1000;
```

3. För **10000 imp/kWh**, byt `1000` till `10000`. Värdet måste vara större än noll.
4. Spara filen och ladda upp programmet igen.

## 6. Ladda upp programmet

1. Anslut D1 mini till datorn via USB, utan sensorn ansluten.
2. Välj kortets COM-port under **Tools → Port**.
3. Stäng **Serial Monitor** och **Serial Plotter**.
4. Klicka på **Verify** (bocken) för att kontrollera koden.
5. Klicka på **Upload** (högerpilen) och vänta tills uppladdningen är klar utan fel.

## 7. Öppna webbsidan

1. Öppna **Tools → Serial Monitor** och välj **9600 baud**.
2. Tryck på kortets **RST/Reset**-knapp.
3. Vänta på `Ansluten till Wi-Fi` och läs raden `IP-adress:`.
4. Anslut datorn eller mobilen till samma lokala nätverk som kortet.
5. Öppna **[http://energi.local/](http://energi.local/)** i webbläsaren.

Om mDNS-namnet inte fungerar, använd IP-adressen från Serial Monitor, exempelvis **`http://192.168.1.123/`**. Använd din egen adress och **http**, inte https.

## 8. Koppla sensorn

Dra ur USB-kabeln före inkoppling. **Sensormatning: 3,3–5 V.** Välj antingen kortets 3V3- eller 5V-stift.

![Kopplingsschema för D1 mini och ljussensor](docs/kopplingsschema.svg)

| D1 mini | Sensor |
| --- | --- |
| **3V3 eller 5V** | **VCC / +** |
| **G / GND** | **GND / −** |
| **D4 (GPIO2)** | **DO / D0**, eller **OUT om utgången är digital** |

Koden använder GPIO2, som heter **D4** på kortet. Använd digitalutgången; lämna eventuell **AO** oansluten. OceanLabz-guidens A0-koppling gäller inte denna kod.

## 9. Placera och justera sensorn

1. Fäst sensorn utanpå elmätaren, riktad mot pulslampan för förbrukning. Öppna inte elmätaren.
2. Skärma av omgivande ljus och anslut USB-strömmen.
3. Vrid justerskruven tills sensorns signalindikator växlar vid varje blinkning och återgår mellan blinkningarna.
4. Vänta på minst två blinkningar. Kontrollera att `Frekvens:` och `Kilowatt:` visas i Serial Monitor och att webbsidan uppdateras.

Efter installationen kan kortet drivas med en USB-strömadapter.

Diagrammet sparar en punkt per minut och visar upp till 60 punkter. Historiken försvinner vid omstart. Senaste kW-värdet ligger kvar om blinkningarna upphör.

## Felsökning

| Problem | Åtgärd |
| --- | --- |
| Ingen COM-port | Prova annan USB-kabel eller USB-port. Installera vid behov CH340-drivrutinen via [WEMOS kortsida](https://www.wemos.cc/en/latest/d1/d1_mini.html). |
| `Access is denied` eller porten är upptagen | Stäng Serial Monitor och andra program som använder porten. Koppla ur och anslut kortet igen. |
| `Failed to write to target RAM (0107)` | Stäng andra program som använder kortet. Prova annan USB-kabel och uppladdningshastigheten 57600. |
| `secrets.h` saknas | Skapa filen enligt steg 4 och lägg den bredvid `.ino`-filen. |
| Ett bibliotek saknas | Installera biblioteken i steg 3. `TimeLib.h` tillhör biblioteket **Time**. |
| Skräptecken vid Reset | Behåll **9600 baud** och vänta på programmets startmeddelanden. |
| Bara anslutningspunkter | Kontrollera Wi-Fi-uppgifterna, 2,4 GHz och täckningen. |
| `energi.local` fungerar inte | Använd IP-adressen och kontrollera att enheterna är på samma lokala nätverk. |
| Inga eller felaktiga mätvärden | Kontrollera D4, digitalutgången, sensorjusteringen och elmätarens impulstal. |
| Kortet startar inte med sensorn | D4 kan hindra uppstart om sensorn håller signalen låg. Flytta signalen till **D2** och ändra samtidigt `const int inputPin = 2;` till **`const int inputPin = 4;`**. Ladda upp igen. |
