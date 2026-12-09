# Energi Web Diagram – se hemmets elanvändning i webbläsaren

En liten ljussensor läser av den blinkande lampan på elmätaren. En D1 mini skickar mätvärdet via hemmets Wi-Fi, och du ser det på en webbsida i mobilen eller datorn.

Webbsidan visar uppskattad **effekt i kW**, alltså hur mycket el hushållet använder just nu. **Energi i kWh** är i stället hur mycket el som har använts under en viss tid. Det här projektet visar inte en sammanräknad förbrukning eller elkostnad.

Du behöver inte kunna programmera för att följa guiden. Du behöver fylla i ditt Wi-Fi-namn och lösenord och välja några inställningar i Arduino IDE.

## 1. Det här behöver du

### Delar

- En **D1 mini med ESP8266**, till exempel från AZ-Delivery.
- En **LDR-ljussensormodul med digital utgång**, märkt `DO`, `D0` eller ibland `OUT`, som fungerar med **3,3 V**. Modulen ska ha en justerskruv för ljusgränsen. Se [sensorn i OceanLabz-guiden](https://www.oceanlabz.in/interface-ldr-sensor-module-with-arduino/).
- Tre kopplingskablar och vid behov ett kopplingsdäck. Stiftlisterna på D1 mini behöver vara fastlödda för att kablarna ska få säker kontakt.
- En USB-kabel som kan överföra **data**, med rätt kontakt för ditt kort. En kabel som bara laddar räcker inte.
- En liten skruvmejsel och ett sätt att fästa och skärma av sensorn, exempelvis ett avtagbart fäste och en mörk hylsa.
- En USB-strömadapter för den färdiga installationen. Kortet kan få ström från datorn under installationen.
- Ett **2,4 GHz-Wi-Fi** som når fram till elmätaren. Ett nätverk som bara använder 5 GHz fungerar inte med ESP8266.

Använd elmätarens **pulslampa för förbrukning**, vanligtvis märkt med exempelvis `1000 imp/kWh`. Använd inte en godtycklig statuslampa. Har mätaren flera lampor, kontrollera i dess manual vilken som visar uttagen aktiv energi.

### Program

| Program | Vad det används till |
| --- | --- |
| [Arduino IDE 2](https://www.arduino.cc/en/software) | Installerar stöd för kortet och för över programmet till D1 mini. |
| En vanlig webbläsare | Visar mätvärdet, till exempel i Firefox, Chrome, Edge eller Safari. |
| Eventuellt en CH340-drivrutin | Gör att datorn hittar D1 minis USB-anslutning. Behövs bara om kortet inte känns igen. |

Installera Arduino IDE för ditt operativsystem. På Windows kör du installationsfilen och följer anvisningarna. På macOS drar du programmet till Program. ESP8266-paketet kräver även **Python 3.7 eller senare på macOS och Linux**; se [installationsanvisningarna för ESP8266](https://arduino-esp8266.readthedocs.io/en/latest/installing.html).

AZ-Delivery D1 mini använder normalt CH340 för USB. Om ingen port dyker upp, hämta drivrutinen via [WEMOS officiella kortsida, länken ”CH340 Driver”](https://www.wemos.cc/en/latest/d1/d1_mini.html). Du behöver ingen separat webbserver eller betald molntjänst.

Datorn behöver internet för att installera program och bibliotek. I drift används internet för klockan, och webbläsaren hämtar diagramverktyget Chart.js från internet. Själva mätvärdena hämtas från D1 mini på ditt lokala nätverk.

## 2. Öppna projektet

Ladda ned hela projektet och packa upp det om det ligger i en ZIP-fil. Programfilen måste ligga i en mapp med samma namn:

```text
Energi_Web_Diagram/
├── Energi_Web_Diagram.ino
├── secrets.example.h
├── secrets.h                 ← din egen fil, skapas i steg 5
├── README.md
└── docs/
    └── kopplingsschema.svg
```

Öppna **`Energi_Web_Diagram.ino`** i Arduino IDE. `.ino` är själva programmet, även kallat en *sketch*. `.h` är en tillhörande fil med inställningar.

## 3. Installera och välj ESP8266-kortet

Arduino IDE behöver ett tillägg för att förstå ESP8266. Det heter **esp8266 by ESP8266 Community**.

1. Öppna **Arkiv → Inställningar / File → Preferences**. På macOS finns inställningarna under Arduino IDE-menyn.
2. Leta upp **Ytterligare URL:er för korthanteraren / Additional Boards Manager URLs**.
3. Lägg till adressen nedan. Om det redan finns adresser där, behåll dem och lägg till denna som en separat post.
4. Spara med **OK**.
5. Öppna **Verktyg → Kort → Korthanterare / Tools → Board → Boards Manager**.
6. Sök efter **esp8266** och installera paketet från **ESP8266 Community**.
7. Välj sedan **Verktyg → Kort → esp8266 → Generic ESP8266 Module**.

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
```

Detta följer [ESP8266-projektets installationsguide](https://arduino-esp8266.readthedocs.io/en/latest/installing.html).

### Inställningar för D1 mini med 4 MB minne

Med **Generic ESP8266 Module** valt, använd följande alternativ under **Verktyg / Tools**. Namnen kan skilja sig något mellan versioner.

| Inställning | Välj |
| --- | --- |
| Board / Kort | **Generic ESP8266 Module** |
| Upload Speed / Uppladdningshastighet | **57600** som en försiktig start |
| CPU Frequency | **80 MHz** |
| Crystal Frequency | **26 MHz** |
| Flash Frequency | **40 MHz** |
| Flash Mode | **DOUT (compatible)** |
| Flash Size | **4MB (FS:none OTA:~1019KB)**, eller ett annat alternativ som börjar med **4MB** |
| Reset Method | **dtr (aka nodemcu)** |

Låt övriga inställningar stå kvar på standardvärden. Tabellen gäller D1 mini med **4 MB**, inte alla lösa ESP8266-moduler.

Det finns också färdiga kortprofiler som **LOLIN(WEMOS) D1 mini (clone)** och **LOLIN(WEMOS) D1 R2 & mini**. En passande D1 mini-profil kan användas i stället för Generic; då sköter profilen flera inställningar åt dig. Du behöver bara välja en profil.

## 4. Installera de tre biblioteken

Ett bibliotek är färdig kod som programmet använder. Öppna **Verktyg → Hantera bibliotek / Tools → Manage Libraries** och installera:

| Sök efter | Välj | Används till |
| --- | --- | --- |
| **NTPClient** | [Fabrice Weinberg](https://github.com/arduino-libraries/NTPClient) | Hämtar tiden från internet. |
| **Time** | [Michael Margolis, underhållet av Paul Stoffregen](https://github.com/PaulStoffregen/Time) | Hanterar klockslag. Filen i koden heter `TimeLib.h`. |
| **Timezone** | [Jack Christensen](https://github.com/JChristensen/Timezone) | Räknar om tiden till lokal tid. |

Wi-Fi, webbserver och mDNS ingår i ESP8266-paketet från steg 3 och behöver inte installeras separat.

## 5. Fyll i ditt Wi-Fi i secrets.h

Det här är **routerns Wi-Fi-namn och Wi-Fi-lösenord**, alltså samma uppgifter som du använder när du ansluter en mobil till nätverket. Det är inte lösenordet till routerns administrationssida.

1. Öppna projektmappen i Utforskaren eller Finder.
2. Kopiera **`secrets.example.h`** och döp kopian till **`secrets.h`** i samma mapp som `.ino`-filen. Om `secrets.h` redan finns, redigera den filen.
3. Kontrollera att filen inte råkat heta `secrets.h.txt`. På Windows kan du visa filnamnstillägg i Utforskaren.
4. Öppna filen i Arduino IDE eller en vanlig textredigerare. Om den inte syns som en flik i IDE:n, stäng och öppna projektet igen.
5. Ändra texten mellan citattecknen på de två raderna:

```cpp
const char* ssid = "MittWifi";
const char* password = "MittWifiLosenord";
```

Behåll citattecknen, semikolonen och resten av filen, inklusive raderna med `#ifndef`, `#define` och `#endif`. Stora och små bokstäver måste stämma. Om en uppgift innehåller `"` eller `\` behöver tecknet skrivas som `\"` respektive `\\` i filen.

Spara filen. **Efter varje ändring av Wi-Fi-uppgifterna måste du ladda upp programmet igen.** Det finns ingen inställningssida för Wi-Fi i webbläsaren.

`secrets.h` undantas från Git genom projektets `.gitignore`. Dela exempelfilen med andra, inte filen med dina egna uppgifter.

## 6. Ladda upp programmet

Gör gärna den första uppladdningen **utan sensorn ansluten**.

1. **Avsluta SignalRGB helt via ikonen vid klockan** om du använder det. Att bara stänga fönstret räcker inte alltid. I den här installationen försökte SignalRGB använda kortet som en ljusslinga och störde kommunikationen.
2. Anslut D1 mini till datorn med USB-datakabeln.
3. Välj **Verktyg → Port / Tools → Port** och kortets port. På Windows heter den exempelvis `COM5`; på macOS eller Linux ser namnet annorlunda ut. Numret är inte fast. Jämför portlistan med kortet urkopplat och inkopplat om du är osäker.
4. Stäng **Serial Monitor** och **Serial Plotter**, även i andra Arduino-fönster.
5. Klicka på **bocken, Verify**, för att kontrollera programmet. Vänta tills kontrollen är klar.
6. Klicka på **högerpilen, Upload**, för att föra över programmet.
7. Vänta tills IDE:n meddelar att uppladdningen är färdig utan fel. I utmatningen syns normalt `Hash of data verified.` och sedan en omstart.

Rader om hur mycket RAM och flash som används är information. De betyder inte i sig att programmet har laddats upp. En rad med **`A fatal esptool.py error occurred`** betyder att uppladdningen misslyckades.

## 7. Hitta webbsidan via namn eller IP-adress

### Läs startmeddelandet

1. Öppna **Verktyg → Serial Monitor** efter en lyckad uppladdning.
2. Ställ hastigheten i monitorns lista till **9600 baud**. Detta är en annan inställning än uppladdningshastigheten.
3. Tryck på D1 minis **RST/Reset**-knapp, utan att hålla någon annan knapp intryckt.
4. Vänta tills nätverket har anslutits. Du bör se ungefär:

```text
Ansluter till Wi-Fi...
Ansluten till Wi-Fi
IP-adress: 192.168.1.123
Webbservern startad!
MDNS-tjänsten startad
```

Adressen ovan är bara ett exempel. **Skriv upp adressen som just ditt kort visar.** Om det bara kommer fler punkter har kortet ännu inte anslutit till Wi-Fi.

### Öppna med det enkla namnet, mDNS

Anslut mobilen eller datorn till samma hemnätverk som D1 mini. Skriv hela adressen i webbläsarens adressfält:

**[http://energi.local/](http://energi.local/)**

mDNS är ett sätt att hitta enheten med ett namn i stället för ett siffernummer. Om namnet inte fungerar, använd IP-adressen nedan. Gästnätverk och vissa routrar eller klienter kan hindra namnuppslagningen.

### Öppna med IP-adressen

Skriv `http://` följt av adressen från Serial Monitor, till exempel **`http://192.168.1.123/`**. Använd **http**, eftersom projektet inte har stöd för https.

Mobilen kan vara på hemmets 5 GHz-nät medan D1 mini använder 2,4 GHz, så länge båda hör till samma lokala nät och får kommunicera med varandra. En mobil som bara använder mobildata når inte kortets lokala adress.

Routern kan ge kortet en annan IP-adress senare. Läs då adressen igen eller reservera en fast adress åt kortet i routern. Adressen `energi.local` kan fortsätta fungera även när IP-adressen ändras.

## 8. Koppla ljussensorn till D1 mini

**Dra ur USB-kabeln innan du flyttar kopplingskablar.** Sensorn får sin ström från kortets **3V3**, inte från 5V. D1 minis signalingångar arbetar med 3,3 V och ska inte anslutas till en 5 V-signal. Se [WEMOS stifttabell](https://www.wemos.cc/en/latest/d1/d1_mini_3.1.0.html).

![Kopplingsschema: D1 mini 3V3 till sensorns VCC, G till GND och D4/GPIO2 till digitalutgången DO/OUT.](docs/kopplingsschema.svg)

[Öppna kopplingsschemat separat](docs/kopplingsschema.svg).

| D1 mini – läs texten på kortet | Ljussensormodul | Funktion |
| --- | --- | --- |
| **3V3** | **VCC** eller **+** | Ström till sensorn, 3,3 V. |
| **G** eller **GND** | **GND** eller **−** | Gemensam jord. |
| **D4** | **DO/D0**, eller **OUT om det är digitalutgången** | Signalen från ljussensorn. |

Koden innehåller `const int inputPin = 2;`. Siffran betyder **GPIO2**, som är märkt **D4** på D1 mini. **D2 är ett annat stift.** Följ texten på dina kort; stiftens ordning varierar mellan sensormoduler.

På en modul med både **AO** och **DO** ska du använda **DO** och lämna AO oansluten. Kontrollera modulens beskrivning om den bara är märkt OUT: utgången måste vara digital för den här koden. En lös LDR eller en modul med enbart analog utgång kan inte ersätta digitalmodulen utan ändringar.

OceanLabz-guiden visar en annan användning med analog ingång **A0**. För det här projektet gäller **D4 och digitalutgången** enligt tabellen ovan.

**Om kortet inte startar med sensorn ansluten:** D4/GPIO2 måste vara hög vid uppstart. Sensorn kan hålla signalen låg och hindra starten. Koppla då bort signalkabeln och prova igen. Se den möjliga ändringen till D2 under felsökningen. Detta beteende beskrivs i [ESP8266-dokumentationen om startlägen](https://arduino-esp8266.readthedocs.io/en/latest/boards.html#boot-messages-and-modes).

## 9. Placera sensorn och justera ljusgränsen

Montera sensorn **utanpå elmätaren**, riktad mot pulslampan. Projektet har ingen elektrisk anslutning till elmätaren. Öppna inte mätaren eller delar med nätspänning och bryt inte någon plombering.

1. Placera LDR:ns ljuskänsliga yta nära och mitt framför pulslampan. Fäst den så att den inte glider.
2. Skärma av dagsljus och rumsljus med en mörk hylsa eller ett litet skydd. Täck inte nödvändiga reglage eller mätarens avläsning.
3. Anslut USB-strömmen och kontrollera att kortet ansluter till Wi-Fi.
4. Vrid modulens lilla justerskruv långsamt, i små steg, tills signalindikatorn växlar i takt med mätarens blinkningar. Vrid åt andra hållet om det blir sämre. Tvinga inte skruven förbi ett eventuellt ändläge.
5. Kontrollera flera blinkningar. Indikatorn ska byta läge vid varje blinkning och återgå mellan dem. Den kan vara tänd eller släckt under själva blinkningen beroende på modulens konstruktion. Lampan som bara visar att modulen har ström är inte signalindikatorn.
6. Vänta på minst två blinkningar och titta i Serial Monitor. När övergångar upptäcks skrivs `Frekvens:` och `Kilowatt:` ut.
7. Kontrollera även med rumsbelysningen tänd och släckt. Om värdet ändras av rumsljuset behöver avskärmningen eller inställningen förbättras.

Justerskruven ställer **gränsen mellan ljust och mörkt**. Den ändrar inte hur blinkningarna räknas om till kW. Den inställningen görs med elmätarens impulstal nedan.

## 10. Kontrollera att kW-värdet stämmer med elmätaren

Läs märkningen vid pulslampan. **`1000 imp/kWh` betyder att 1000 blinkningar motsvarar 1 kWh.** Programmet är för närvarande inställt för just **1000 impulser per kWh**.

Med den inställningen motsvarar ungefär en blinkning per sekund **3,6 kW**. En blinkning var tionde sekund motsvarar cirka **0,36 kW**.

Om din mätare exempelvis är märkt **10000 imp/kWh** behöver du ändra beräkningen i `Energi_Web_Diagram.ino`. Sök efter:

```cpp
kilowatts = totalRisesPerHour / 1000.0;
```

Byt i detta exempel till:

```cpp
kilowatts = totalRisesPerHour / 10000.0;
```

Använd talet från **din egen mätare**, spara och ladda upp igen. Utan denna anpassning blir värdet fel, även om sensorn ser varje blinkning.

Du kan kontrollera riktningen genom att slå på en vanlig apparat med känd ungefärlig effekt. När hushållets övriga användning är någorlunda stabil ska blinkningarna komma tätare och värdet öka ungefär så mycket som apparaten förbrukar. Jämför gärna med elmätarens egen visning av aktuell effekt om den har en sådan.

### Vad du kan förvänta dig av nuvarande program

- Effekten uppskattas från tiden mellan två signalövergångar. Vid låg användning tar det längre tid innan ett nytt värde finns.
- **Senaste värdet ligger kvar när pulserna upphör.** Programmet sätter inte automatiskt värdet till noll efter en viss tid.
- Webbläsaren hämtar värden ungefär varje sekund. En punkt i diagrammet sparas varje minut; upp till 60 punkter, alltså ungefär en timme, ryms i minnet.
- Historiken finns bara så länge kortet har ström och försvinner vid omstart. Ingen historik sparas på disk eller i en molntjänst.
- En LDR kan vara för långsam för mycket korta blinkningar. Även programmet kan missa pulser när det arbetar med nätverket. Om resultatet är ostadigt eller för lågt trots rätt inställning kan en snabbare optisk sensor och ändrad programkod behövas.
- Använd värdet som en hjälp att förstå elanvändningen. Elmätarens avläsning är underlaget för faktisk förbrukning.

När allt fungerar kan du ersätta datorn med en USB-strömadapter. Kortet startar programmet och ansluter till det sparade nätverket automatiskt. Mobilen eller datorn behöver bara öppna webbsidan.

## Felsökning

| Det du ser | Börja med detta |
| --- | --- |
| `secrets.h: No such file or directory` | Kopiera exempelfilen enligt steg 5. Kontrollera namn, filändelse och att den ligger bredvid `.ino`-filen. |
| `NTPClient.h`, `TimeLib.h` eller `Timezone.h` saknas | Installera rätt bibliotek enligt steg 4. Biblioteket för `TimeLib.h` heter **Time**. |
| Ingen port visas | Prova en annan USB-datakabel och USB-port. Kontrollera eventuell CH340-drivrutin. |
| `could not open port`, `PermissionError(13)` eller `Access is denied` | Avsluta SignalRGB helt. Stäng Serial Monitor, Serial Plotter och andra program som använder porten. Koppla ur och anslut kortet igen. |
| `Failed to write to target RAM (result was 0107)` | Avsluta SignalRGB även vid detta fel. Prova sedan 57600 som uppladdningshastighet, en annan datakabel och en USB-port direkt i datorn. Ett sådant fel är inte ett besked om att programmets RAM är fullt. |
| Skräptecken direkt efter Reset | En kort starttext skickas med 74880 baud. Låt monitorn stå på **9600** för projektets egna meddelanden och vänta några sekunder. |
| Bara anslutningspunkter i Serial Monitor | Kontrollera Wi-Fi-namn, lösenord, 2,4 GHz och täckning vid mätaren. Ändrade uppgifter kräver ny uppladdning. |
| `energi.local` fungerar inte | Prova IP-adressen från Serial Monitor. Kontrollera att enheterna är på samma lokala nät och inte isolerade i ett gästnät. |
| Sidan visar `Laddar...` eller diagrammet saknas | Vänta några sekunder. Kontrollera webbläsarens internetåtkomst: diagramverktyget hämtas externt. Prova `http://DIN-IP/data.txt`; där ska ett mätvärde visas som vanlig text. |
| Diagrammets tider är fel | Kortet behöver nå en tidsserver på internet. Koden har dessutom en tidsregel för vintertidsbytet som ligger en timme tidigt; tidsvisningen runt den omställningen behöver korrigeras i koden. |
| Inga mätvärden efter starten | Kontrollera 3V3, GND och **D4**, att digitalutgången används och att signalindikatorn växlar med lampan. Vänta på minst två blinkningar. En historikrad skrivs normalt även ut varje minut. |
| Orimliga eller hoppande värden | Kontrollera impulstalet, avskärmningen och justerskruven. En blinkning ska ge en tydlig ändring och sedan återgång, utan fladder. |
| Kortet startar bara utan sensorn | Prova att flytta signalkabeln från **D4 till D2** och samtidigt ändra `const int inputPin = 2;` till **`const int inputPin = 4;`**. Ladda upp igen. Båda ändringarna behövs; kopplingsschemat i denna guide visar standardkopplingen D4. |

Om porten fortfarande är låst när Arduino IDE är helt stängt kan ett annat bakgrundsprogram använda den. Se [Arduinos guide för att hitta programmet som blockerar porten](https://support.arduino.cc/hc/en-us/articles/4407830972050-Find-and-stop-process-blocking-a-port). Att `serial-discovery` startar tillsammans med Arduino IDE är normalt och betyder inte i sig att Serial Monitor är öppen.

## Byta Wi-Fi eller namn senare

**Nytt nätverk eller lösenord:** ändra `ssid` och `password` i `secrets.h` och ladda upp igen via USB.

**Annat webbadressnamn:** ändra `String mDnsName = "energi";` i `.ino`-filen till exempelvis `String mDnsName = "elmatare";`, spara och ladda upp igen. Då blir adressen **`http://elmatare.local/`**. Använd ett kort namn utan mellanslag, å, ä eller ö. Om flera sådana här enheter finns i samma nätverk behöver de olika namn.

Webbsidan har ingen inloggning. Använd den på hemnätverket; den här guiden förutsätter ingen öppning av portar i routern för åtkomst utifrån.
