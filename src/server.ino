#include <WiFi.h>
#include <ESP32Servo.h>

const char *ssid = "WIFI-SSID-HERE";
const char *password = "WIFI-PASSWORD-HERE";
const String gatekeeper_key = "SERVER-PASSWORD-HERE";

Servo Knob_Servo;
WiFiServer server(80);

String currentStatus = "LOCKED";
unsigned long lastConnectedTime = 0;
const unsigned long wifiTimeout = 15000;
bool failSafeActive = false;

// Deadlock
unsigned long deadlockExpireTime = 0;
bool isDeadlocked = false;

void setup()
{
    Serial.begin(115200);
    ESP32PWM::allocateTimer(0);
    Knob_Servo.setPeriodHertz(50);
    Knob_Servo.attach(4, 500, 2400);

    Knob_Servo.write(180);

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    server.begin();
}

void loop()
{
    if (WiFi.status() == WL_CONNECTED)
    {
        lastConnectedTime = millis();
    }
    else if (!failSafeActive && (millis() - lastConnectedTime > wifiTimeout))
    {
        Knob_Servo.write(0);
        currentStatus = "EMERGENCY OPEN";
        failSafeActive = true;
        WiFi.begin(ssid, password);
    }

    if (isDeadlocked && millis() > deadlockExpireTime)
        isDeadlocked = false;

    WiFiClient client = server.available();
    if (client)
    {
        String request = "";
        unsigned long timeout = millis() + 2000;
        while (client.connected() && millis() < timeout)
        {
            if (client.available())
            {
                char c = client.read();
                request += c;
                if (c == '\n')
                {
                    if (request.indexOf("HTTP") != -1 && request.indexOf("GET") != -1)
                    {

                        if (request.indexOf("GET /OPEN") >= 0 && !isDeadlocked)
                        {
                            Knob_Servo.write(180); // ALOHOMORA = OPEN (0)
                            currentStatus = "OPENED";
                        }
                        if (request.indexOf("GET /CLOSE") >= 0)
                        {
                            Knob_Servo.write(0); // COLLOPORTUS = CLOSED (180)
                            currentStatus = "LOCKED";
                        }
                        if (request.indexOf("GET /STUPEFY") >= 0)
                        {
                            if (!isDeadlocked)
                            {
                                Knob_Servo.write(0);
                                isDeadlocked = true;
                                deadlockExpireTime = millis() + 60000;
                                currentStatus = "STUPEFIED";
                            }
                        }

                        // --- HTML RESPONSE ---
                        client.println("HTTP/1.1 200 OK");
                        client.println("Content-type:text/html");
                        client.println();
                        client.println("<!DOCTYPE html><html><head>");
                        client.println("<meta name='viewport' content='width=device-width, initial-scale=1'>");
                        client.println("<link href='https://fonts.googleapis.com/css2?family=Henny+Penny&family=IM+Fell+English+SC&display=swap' rel='stylesheet'>");

                        client.println("<style>");
                        client.println("body { background: #1a0f0f; color: #f4e4bc; font-family: 'IM Fell English SC', serif; text-align: center; }");
                        client.println(".parchment { background: #f4e4bc; border: 5px solid #d4af37; padding: 20px; max-width: 400px; margin: 20px auto; color: #2c1a1a; box-shadow: 0 0 30px #d4af37; }");
                        client.println(".btn { width: 90%; padding: 18px; margin: 10px auto; font-family: 'Henny Penny', cursive; font-size: 22px; border-radius: 8px; cursor: pointer; display: block; text-decoration: none; border: 2px solid rgba(0,0,0,0.2); }");

                        // THEME COLORS
                        client.println(".open { background: #008080; color: #ffffff; }");    // Celestial Teal
                        client.println(".locked { background: #d2b48c; color: #2c1a1a; }");  // Parchment Tan
                        client.println(".stupefy { background: #a30000; color: #ffffff; }"); // Deep Red
                        client.println(".disabled { background: #555 !important; color: #888 !important; pointer-events: none; }");
                        client.println("h1 { font-family: 'Henny Penny', cursive; color: #2c1a1a; }");
                        client.println("</style></head>");

                        client.println("<body><div class='parchment'><h1>Ministry of Doors</h1>");

                        // AUTH GATE
                        client.println("<div id='gate'><h3>Prove your worth (Password)</h3>");
                        client.println("<input type='password' id='pass' style='padding:10px;'><br><br>");
                        client.println("<button onclick='checkPass()' class='btn open'>Enter</button></div>");

                        client.println("<div id='controls' style='display:none;'>");

                        // STATUS DISPLAY
                        client.print("<h2 style='letter-spacing:2px;'>STATUS: ");
                        client.print(currentStatus);
                        client.println("</h2>");

                        if (isDeadlocked)
                        {
                            int timeLeft = (deadlockExpireTime - millis()) / 1000;
                            client.print("<h3 style='color:red;'>SYSTEM STUNNED: ");
                            client.print(timeLeft);
                            client.println("s</h3>");
                            client.println("<div class='btn disabled'>ALOHOMORA</div>");
                        }
                        else
                        {
                            client.println("<a href='/OPEN' class='btn open'>ALOHOMORA</a>");
                        }

                        client.println("<a href='/CLOSE' class='btn locked'>COLLOPORTUS</a>");
                        client.println("<a href='/STUPEFY' class='btn stupefy'>STUPEFY!</a>");
                        client.println("</div></div>");

                        client.println("<script>");
                        client.println("function checkPass(){ var p=document.getElementById('pass').value; if(p==='isstiaung'){ document.getElementById('gate').style.display='none'; document.getElementById('controls').style.display='block'; sessionStorage.setItem('auth','1'); } else { alert('Wrong!'); } }");
                        client.println("if(sessionStorage.getItem('auth')=='1'){ document.getElementById('gate').style.display='none'; document.getElementById('controls').style.display='block'; }");
                        if (isDeadlocked)
                            client.println("setTimeout(function(){ location.reload(); }, 1000);");
                        client.println("</script></body></html>");
                        break;
                    }
                }
            }
        }
        client.stop();
    }
}