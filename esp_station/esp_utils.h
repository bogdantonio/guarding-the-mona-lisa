#ifndef ESP_UTILS_H
#define ESP_UTILS_H

#include <WiFiClient.h>

#define SETUP_INIT "SETUP: Initializing ESP32 dev board"
#define SETUP_ERROR "!!ERROR!! SETUP: Unable to start SoftAP mode"
#define SETUP_SERVER_START "SETUP: HTTP server started --> IP addr: "
#define SETUP_SERVER_PORT " on port: "
#define INFO_NEW_CLIENT "New client connected"
#define INFO_DISCONNECT_CLIENT "Client disconnected"

#define HTTP_HEADER "HTTP/1.1 200 OK\r\nContent-type:text/html\r\n\r\n"
#define HTML_WELCOME "<h1>Nothing to report!</h1>"
#define HTML_STOLEN "<h1>The painting has been stolen! <br> Closing the gates! <br> The police is on its way!</h1>"
#define HTML_HOT "<h1>The temperature is too high!</h1>"
#define HTML_HUMID "<h1>The environment is too humid!</h1>"

extern const char *SSID;
extern const char *PASS;
extern const int HTTP_PORT_NO;

void lightItUp(int rpin, int red, 
               int gpin, int green, 
               int bpin, int blue);
              
void printWelcomePage(WiFiClient client);
void printStolenPage(WiFiClient client);
void printHotPage(WiFiClient client);
void printHumidPage(WiFiClient client);

#endif  // ESP_UTILS_H
