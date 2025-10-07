#pragma once
#include <Arduino.h>
#include <Wifi.h>
#include <SPI.h>
#include <ESP_SSLClient.h>
#include "EthernetLarge.h"
#include <WiFiClientSecure.h>
#ifdef USE_GSM
#include <TinyGsmClient.h>
#endif

#define ETH_EN_PIN 5

class NetManager
{
public:
    enum class InterfaceType
    {
        NONE,
        WIFI,
        ETHERNET,
        GSM
    };

    NetManager();

    // --- Инициализация ---
    void begin();

    // --- Подключение к хосту ---
    bool connect(const char *host, uint16_t port, bool secure = false, InterfaceType type = InterfaceType::NONE);

    size_t write(const uint8_t *data, size_t len, InterfaceType type);
    int read(uint8_t *buf, size_t len, InterfaceType type);
    bool available(InterfaceType type);
    void stop(InterfaceType type);
    bool setStaticIP(IPAddress ip, IPAddress gateway, IPAddress subnet,
                     InterfaceType type = InterfaceType::NONE,
                     IPAddress dns1 = IPAddress(8, 8, 8, 8),
                     IPAddress dns2 = IPAddress(8, 8, 4, 4));

    bool setDynamicIP(InterfaceType type = InterfaceType::NONE);

    IPAddress getIP(InterfaceType type = InterfaceType::NONE);
    bool startAccessPoint(const char *ssid, const char *password = nullptr,
                          uint8_t channel = 1, bool hidden = false,
                          uint8_t maxConnections = 4);

    bool stopAccessPoint();
    bool setAPConfig(IPAddress ip, IPAddress gateway, IPAddress subnet);
    bool setSTACredentials(const char *ssid, const char *password);
    uint8_t getConnectedClients();
    String getAPSSID();
    IPAddress getAPIP();
    bool isAPMode();
    bool enableSTAMode(bool enable);
    bool isSTAEnabled();
    bool isSTAConnected();
    bool reconnectWiFi(const char *ssid, const char *password);
    InterfaceType current();

    WiFiClient& getWifiClient();
    WiFiClientSecure& getWifiClientSecure();
    EthernetClient& getEthernetClient();
    ESP_SSLClient& getEthernetClientSecure(); 
private:

    bool connectSTA();
    // --- Ethernet ---
    uint8_t mac_eth[6];
    EthernetClient eth;
    ESP_SSLClient ssl_client;
    bool ethReady = false;

    // --- WiFi ---
    WiFiClient wifi;
    WiFiClientSecure wifiSecure;
    IPAddress AP_IP;
    IPAddress AP_MASK;
    const char *ssid;
    const char *pswd;
    bool wifiReady = false;
    bool apMode = false;
    const char *sta_ssid;
    const char *sta_pswd;
    bool enableSTA;

#ifdef USE_GSM
    // --- GSM ---
    TinyGsm modem{Serial2};
    TinyGsmClient gsm{modem};
    TinyGsmClientSecure gsmSecure{modem};
    bool gsmReady = false;
    const char *apn = "internet";
    const char *user = "";
    const char *pass = "";
#endif
};