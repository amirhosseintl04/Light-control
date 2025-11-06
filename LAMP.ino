// #include <WiFi.h>
// #include <WebServer.h>

// // 🔹 تنظیمات هات‌اسپات گوشی
// const char* ssid = "Esp32";               
// const char* password = "1234567876543212";

// WebServer server(80);

// const int relayPin = 23;   // پینی که به بیس ترانزیستور (از طریق مقاومت) وصل شده
// bool relayState = false;   // false = خاموش

// // 🔸 تابع تولید صفحه HTML
// String htmlPage() {
//   String stateColor = relayState ? "#ffeb3b" : "#555"; // رنگ لامپ
//   String stateText = relayState ? "روشن" : "خاموش";
//   String btnClass = relayState ? "off" : "on";
//   String btnText = relayState ? "خاموش کن" : "روشن کن";

//   String page = "<!DOCTYPE html><html lang='fa'><head><meta charset='UTF-8'>";
//   page += "<meta name='viewport' content='width=device-width,initial-scale=1.0'>";
//   page += "<title>کنترل لامپ با ESP32</title>";
//   page += "<style>";
//   page += "body{background:#1e1e1e;color:white;font-family:sans-serif;text-align:center;padding:30px;}";
//   page += ".lamp{width:120px;height:120px;border-radius:50%;margin:40px auto;background:" + stateColor + ";";
//   page += "box-shadow:0 0 50px " + String(relayState ? "#ffeb3b" : "#000") + ";transition:0.5s;}";
//   page += "h2{font-size:26px;margin-bottom:10px;}";
//   page += "button{font-size:18px;padding:15px 40px;border:none;border-radius:30px;cursor:pointer;transition:0.3s;}";
//   page += ".on{background:#2ecc71;color:white;}";
//   page += ".off{background:#e74c3c;color:white;}";
//   page += "button:hover{opacity:0.8;}";
//   page += "footer{margin-top:40px;font-size:14px;color:#aaa;}";
//   page += "</style></head><body>";

//   page += "<h2>💡کنترل لامپ</h2>";
//   page += "<div class='lamp'></div>";
//   page += "<p>وضعیت فعلی: <b style='color:" + String(relayState ? "#ffeb3b" : "#bbb") + ";'>" + stateText + "</b></p>";
//   page += "<form action='/" + btnClass + "' method='GET'><button class='" + btnClass + "'>" + btnText + "</button></form>";
//   page += "<footer><p>IP دستگاه: " + WiFi.localIP().toString() + "</p></footer>";
//   page += "</body></html>";
//   return page;
// }

// void handleRoot() {
//   server.send(200, "text/html", htmlPage());
// }

// void handleOn() {
//   digitalWrite(relayPin, HIGH);
//   relayState = true;
//   server.sendHeader("Location", "/");
//   server.send(303);
// }

// void handleOff() {
//   digitalWrite(relayPin, LOW);
//   relayState = false;
//   server.sendHeader("Location", "/");
//   server.send(303);
// }

// void setup() {
//   Serial.begin(115200);
//   pinMode(relayPin, OUTPUT);
//   digitalWrite(relayPin, LOW); // شروع خاموش

//   WiFi.begin(ssid, password);
//   Serial.print("در حال اتصال به هات‌اسپات ...");
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//     Serial.print(".");
//   }
//   Serial.println("\n✅ وصل شد!");
//   Serial.print("IP: ");
//   Serial.println(WiFi.localIP());

//   server.on("/", handleRoot);
//   server.on("/on", handleOn);
//   server.on("/off", handleOff);
//   server.begin();
//   Serial.println("🌐 سرور وب آماده است!");
// }

// void loop() {
//   server.handleClient();
// }
#include <WiFi.h>
#include <WebServer.h>

// 🔹 تنظیمات WiFi (هات‌اسپات گوشی یا مودم)
const char* ssid = "Esp32";
const char* password = "1234567876543212";

WebServer server(80);

// 🔹 پین‌های رله‌ها (Active High)
const int relay1Pin = 26;
const int relay2Pin = 14;

bool relay1State = false;
bool relay2State = false;

// 🔸 تابع تولید صفحه HTML
String htmlPage() {
  // رنگ و متن هر رله
  String color1 = relay1State ? "#ffeb3b" : "#555";
  String text1 = relay1State ? "ON" : "OFF";
  String btnClass1 = relay1State ? "off" : "on";
  String btnText1 = relay1State ? "TURN OFF" : "TURN ON";

  String color2 = relay2State ? "#ffeb3b" : "#555";
  String text2 = relay2State ? "ON" : "OFF";
  String btnClass2 = relay2State ? "off" : "on";
  String btnText2 = relay2State ? "TURN OFF" : "TURN ON";

  // HTML اصلی
  String page = "<!DOCTYPE html><html lang='fa'><head><meta charset='UTF-8'>";
  page += "<meta name='viewport' content='width=device-width,initial-scale=1.0'>";
  page += "<title>کنترل دو رله با ESP32</title>";
  page += "<style>";
  page += "body{background:#1e1e1e;color:white;font-family:sans-serif;text-align:center;padding:30px;}";
  page += ".lamp{width:120px;height:120px;border-radius:50%;margin:20px auto;transition:0.5s;}";
  page += "h2{font-size:26px;margin-bottom:10px;}";
  page += "button{font-size:18px;padding:12px 35px;border:none;border-radius:30px;cursor:pointer;transition:0.3s;}";
  page += ".on{background:#2ecc71;color:white;}";
  page += ".off{background:#e74c3c;color:white;}";
  page += "button:hover{opacity:0.8;}";
  page += "footer{margin-top:40px;font-size:14px;color:#aaa;}";
  page += ".card{background:#2c2c2c;padding:25px;border-radius:20px;margin:20px auto;max-width:300px;box-shadow:0 0 10px #000;}";
  page += "</style></head><body>";

  // page += "<h2>💡 کنترل دو لامپ (رله)</h2>";

  // 🔸 کارت رله 1
  page += "<div class='card'>";
  page += "<div class='lamp' style='background:" + color1 + ";box-shadow:0 0 50px " + (relay1State ? String("#ffeb3b") : String("#000")) + ";'></div>";
  page += String("<p>💡1: <b style='color:") + (relay1State ? "#ffeb3b" : "#bbb") + ";'>" + text1 + "</b></p>";
  page += "<form action='/" + btnClass1 + "1' method='GET'><button class='" + btnClass1 + "'>" + btnText1 + "</button></form>";
  page += "</div>";

  // 🔸 کارت رله 2
  page += "<div class='card'>";
  page += "<div class='lamp' style='background:" + color2 + ";box-shadow:0 0 50px " + (relay2State ? String("#ffeb3b") : String("#000")) + ";'></div>";
  page += String("<p>💡2: <b style='color:") + (relay2State ? "#ffeb3b" : "#bbb") + ";'>" + text2 + "</b></p>";
  page += "<form action='/" + btnClass2 + "2' method='GET'><button class='" + btnClass2 + "'>" + btnText2 + "</button></form>";
  page += "</div>";

  page += "<footer><p>IP Device: " + WiFi.localIP().toString() + "</p></footer>";
  page += "</body></html>";
  return page;
}

// 🔹 هندلر صفحه اصلی
void handleRoot() {
  server.send(200, "text/html", htmlPage());
}

// 🔹 کنترل رله ۱
void handleOn1() {
  digitalWrite(relay1Pin, HIGH);
  relay1State = true;
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOff1() {
  digitalWrite(relay1Pin, LOW);
  relay1State = false;
  server.sendHeader("Location", "/");
  server.send(303);
}

// 🔹 کنترل رله ۲
void handleOn2() {
  digitalWrite(relay2Pin, HIGH);
  relay2State = true;
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOff2() {
  digitalWrite(relay2Pin, LOW);
  relay2State = false;
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);

  pinMode(relay1Pin, OUTPUT);
  pinMode(relay2Pin, OUTPUT);

  // هر دو رله در شروع خاموش (LOW)
  digitalWrite(relay1Pin, LOW);
  digitalWrite(relay2Pin, LOW);

  // اتصال به WiFi
  WiFi.begin(ssid, password);
  Serial.print("در حال اتصال به هات‌اسپات ...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n✅ وصل شد!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // مسیرها
  server.on("/", handleRoot);
  server.on("/on1", handleOn1);
  server.on("/off1", handleOff1);
  server.on("/on2", handleOn2);
  server.on("/off2", handleOff2);

  server.begin();
  Serial.println("🌐 سرور وب آماده است!");
}

void loop() {
  server.handleClient();
}
