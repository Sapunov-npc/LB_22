#include "net/net_manager.h"

// for temp ini ssid with static values, ip and mask for ap pointer
NetManager::NetManager() : ssid("LogicBox_22"), pswd("12345678"), AP_IP(192, 168, 4, 1), AP_MASK(255, 255, 255, 0),
                           sta_ssid(nullptr), sta_pswd(nullptr), enableSTA(false)
{
}

void NetManager::begin()
{
    // WiFi AP - всегда запускаем
    WiFi.mode(WIFI_AP_STA); // Режим AP + STA

    apMode = WiFi.softAP(ssid, pswd) && WiFi.softAPConfig(AP_IP, AP_IP, AP_MASK);

    Serial.println("Access Point started");
    Serial.print("AP SSID: ");
    Serial.println(ssid);
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());

    // WiFi STA - подключаем только если есть данные и включен флаг
    if (enableSTA && sta_ssid != nullptr && sta_pswd != nullptr)
    {
        Serial.print("Connecting to WiFi STA: ");
        Serial.println(sta_ssid);

        WiFi.begin(sta_ssid, sta_pswd);

        int attempts = 0;
        while (WiFi.status() != WL_CONNECTED && attempts < 20) // 10 секунд таймаут
        {
            delay(500);
            Serial.print(".");
            attempts++;
        }

        if (WiFi.status() == WL_CONNECTED)
        {
            Serial.println(" WiFi STA connected");
            Serial.print("STA IP: ");
            Serial.println(WiFi.localIP());
            wifiReady = true;
        }
        else
        {
            Serial.println(" WiFi STA connection failed");
            wifiReady = false;
        }
    }
    else
    {
        Serial.println("WiFi STA disabled or credentials not set");
        wifiReady = false;
    }
    wifiSecure.setInsecure();
    // Ethernet
    esp_read_mac(mac_eth, ESP_MAC_ETH);
    SPI.begin();
    delay(100);
    Ethernet.init(ETH_EN_PIN);
    delay(100);
    if (Ethernet.begin(mac_eth))
    {
        Serial.println("Ethernet connected");
        ethReady = true;
    }
    ssl_client.setInsecure();
    ssl_client.setClient(&eth);

#ifdef USE_GSM
    // GSM
    modem.restart();
    if (modem.gprsConnect(apn, user, pass))
    {
        Serial.println("GSM connected");
        gsmReady = true;
    }
#endif
}

bool NetManager::setSTACredentials(const char *ssid, const char *password)
{
    sta_ssid = ssid;
    sta_pswd = password;

    Serial.println("STA credentials updated");

    // Если STA включен, пытаемся подключиться
    if (enableSTA && ssid != nullptr && password != nullptr)
    {
        return connectSTA();
    }

    return true;
}

bool NetManager::enableSTAMode(bool enable)
{
    enableSTA = enable;

    if (enable && sta_ssid != nullptr && sta_pswd != nullptr)
    {
        // Включаем STA и подключаемся
        return connectSTA();
    }
    else if (!enable && wifiReady)
    {
        // Отключаем STA, но оставляем AP
        WiFi.disconnect();
        WiFi.mode(WIFI_AP); // Только AP режим
        wifiReady = false;
        Serial.println("WiFi STA disabled");
        return true;
    }

    return true;
}

bool NetManager::connectSTA()
{
    if (sta_ssid == nullptr || sta_pswd == nullptr)
    {
        Serial.println("STA credentials not set");
        return false;
    }

    // Устанавливаем режим AP+STA если был только AP
    if (WiFi.getMode() == WIFI_AP)
    {
        WiFi.mode(WIFI_AP_STA);
    }

    WiFi.begin(sta_ssid, sta_pswd);
    Serial.print("Connecting to WiFi STA: ");
    Serial.println(sta_ssid);

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) // 10 секунд таймаут
    {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED)
    {
        Serial.println(" WiFi STA connected");
        Serial.print("STA IP: ");
        Serial.println(WiFi.localIP());
        wifiReady = true;
        return true;
    }
    else
    {
        Serial.println(" WiFi STA connection failed");
        wifiReady = false;
        return false;
    }
}

bool NetManager::isSTAEnabled()
{
    return enableSTA;
}

bool NetManager::isSTAConnected()
{
    return wifiReady && (WiFi.status() == WL_CONNECTED);
}

bool NetManager::setStaticIP(IPAddress ip, IPAddress gateway, IPAddress subnet, InterfaceType type, IPAddress dns1, IPAddress dns2)
{
    bool result = false;

    if (type == InterfaceType::NONE)
    {
        // Устанавливаем для всех доступных интерфейсов
        if (wifiReady)
        {
            WiFi.config(ip, gateway, subnet, dns1, dns2);
            result = true;
            Serial.println("WiFi static IP configured");
        }
        if (ethReady)
        {
            Ethernet.setLocalIP(ip);
            Ethernet.setGatewayIP(gateway);
            Ethernet.setSubnetMask(subnet);
            Ethernet.setDnsServerIP(dns1);
            result = true;
            Serial.println("Ethernet static IP configured");
        }
    }
    else
    {
        switch (type)
        {
        case InterfaceType::WIFI:
            if (wifiReady)
            {
                WiFi.config(ip, gateway, subnet, dns1, dns2);
                result = true;
                Serial.println("WiFi static IP configured");
            }
            else
            {
                Serial.println("WiFi not ready for static IP configuration");
            }
            break;

        case InterfaceType::ETHERNET:
            if (ethReady)
            {
                Ethernet.setLocalIP(ip);
                Ethernet.setGatewayIP(gateway);
                Ethernet.setSubnetMask(subnet);
                Ethernet.setDnsServerIP(dns1);
                result = true;
                Serial.println("Ethernet static IP configured");
            }
            else
            {
                Serial.println("Ethernet not ready for static IP configuration");
            }
            break;

        default:
            Serial.println("Static IP not supported for this interface type");
            break;
        }
    }

    return result;
}

bool NetManager::setDynamicIP(InterfaceType type)
{
    bool result = false;

    if (type == InterfaceType::NONE)
    {
        // Переключаем все доступные интерфейсы на DHCP
        if (wifiReady)
        {
            WiFi.config(0U, 0U, 0U); // Сброс к DHCP
            result = true;
            Serial.println("WiFi switched to DHCP");
        }
        if (ethReady)
        {
            // Для Ethernet нужно переподключиться для получения DHCP
            Ethernet.begin(mac_eth);
            result = true;
            Serial.println("Ethernet switched to DHCP");
        }
    }
    else
    {
        switch (type)
        {
        case InterfaceType::WIFI:
            if (wifiReady)
            {
                WiFi.config(0U, 0U, 0U); // Сброс к DHCP
                result = true;
                Serial.println("WiFi switched to DHCP");
            }
            else
            {
                Serial.println("WiFi not ready");
            }
            break;

        case InterfaceType::ETHERNET:
            if (ethReady)
            {
                Ethernet.begin(mac_eth); // Переподключение с DHCP
                result = true;
                Serial.println("Ethernet switched to DHCP");
            }
            else
            {
                Serial.println("Ethernet not ready");
            }
            break;

        default:
            Serial.println("DHCP switching not supported for this interface type");
            break;
        }
    }

    return result;
}

IPAddress NetManager::getIP(InterfaceType type)
{
    if (type == InterfaceType::NONE)
    {
        // Возвращаем IP текущего активного интерфейса
        InterfaceType currentType = current();
        return getIP(currentType);
    }

    switch (type)
    {
    case InterfaceType::WIFI:
        if (wifiReady)
            return WiFi.localIP(); // STA IP
        else if (apMode)
            return WiFi.softAPIP(); // AP IP если STA не подключен
        break;

    case InterfaceType::ETHERNET:
        if (ethReady)
            return Ethernet.localIP();
        break;

    default:
        break;
    }

    return IPAddress(0, 0, 0, 0);
}

bool NetManager::startAccessPoint(const char *ssid, const char *password, uint8_t channel, bool hidden, uint8_t maxConnections)
{
    // Не отключаем STA, просто перенастраиваем AP
    bool result = false;

    if (password && strlen(password) > 0)
    {
        // Защищенная точка доступа
        result = WiFi.softAP(ssid, password, channel, hidden, maxConnections);
    }
    else
    {
        // Открытая точка доступа
        result = WiFi.softAP(ssid, NULL, channel, hidden, maxConnections);
    }

    if (result)
    {
        apMode = true;
        Serial.println("Access Point reconfigured");
        Serial.print("AP SSID: ");
        Serial.println(ssid);
        Serial.print("AP IP: ");
        Serial.println(WiFi.softAPIP());
        Serial.print("AP MAC: ");
        Serial.println(WiFi.softAPmacAddress());
    }
    else
    {
        Serial.println("Failed to reconfigure Access Point");
    }

    return result;
}

bool NetManager::stopAccessPoint()
{
    Serial.println("Access Point cannot be stopped - it's always enabled");
    return false; // AP всегда включен
}

bool NetManager::setAPConfig(IPAddress ip, IPAddress gateway, IPAddress subnet)
{
    if (!apMode)
    {
        Serial.println("Access Point is not active");
        return false;
    }

    bool result = WiFi.softAPConfig(ip, gateway, subnet);

    if (result)
    {
        Serial.println("AP IP configuration updated");
        Serial.print("AP IP: ");
        Serial.println(WiFi.softAPIP());
    }
    else
    {
        Serial.println("Failed to configure AP IP");
    }

    return result;
}

uint8_t NetManager::getConnectedClients()
{
    if (!apMode)
    {
        Serial.println("Access Point is not active");
        return 0;
    }

    return WiFi.softAPgetStationNum();
}

bool NetManager::isAPMode()
{
    return apMode;
}

String NetManager::getAPSSID()
{
    if (apMode)
    {
        return WiFi.softAPSSID();
    }
    return "";
}

IPAddress NetManager::getAPIP()
{
    if (apMode)
    {
        return WiFi.softAPIP();
    }
    return IPAddress(0, 0, 0, 0);
}

bool NetManager::reconnectWiFi(const char *ssid, const char *password)
{
    // Обновляем учетные данные и переподключаемся
    setSTACredentials(ssid, password);

    if (!enableSTA)
    {
        enableSTAMode(true);
    }

    return connectSTA();
}

bool NetManager::connect(const char *host, uint16_t port, bool secure, InterfaceType type)
{
    if (type == InterfaceType::NONE)
    {
        // Выбор по приоритету: Ethernet > WiFi > GSM
        if (ethReady)
        {
            if (secure)
                return ssl_client.connect(host, port);
            return eth.connect(host, port);
        }
        else if (wifiReady)
        {
            if (secure)
                return wifiSecure.connect(host, port);
            return wifi.connect(host, port);
        }
#ifdef USE_GSM
        else if (gsmReady)
        {
            if (secure)
                return gsmSecure.connect(host, port);
            return gsm.connect(host, port);
        }
#endif
    }
    else
    {
        // Выбор по указанному типу
        switch (type)
        {
        case InterfaceType::ETHERNET:
            if (ethReady)
            {
                if (secure)
                    return ssl_client.connect(host, port);
                return eth.connect(host, port);
            }
            break;

        case InterfaceType::WIFI:
            if (wifiReady)
            {
                if (secure)
                    return wifiSecure.connect(host, port);
                return wifi.connect(host, port);
            }
            break;

#ifdef USE_GSM
        case InterfaceType::GSM:
            if (gsmReady)
            {
                if (secure)
                    return gsmSecure.connect(host, port);
                return gsm.connect(host, port);
            }
            break;
#endif
        default:
            break;
        }
    }

    return false;
}

size_t NetManager::write(const uint8_t *data, size_t len, InterfaceType type)
{
    if (type == InterfaceType::NONE)
    {
        // Выбор по приоритету подключения
        if (eth.connected())
            return eth.write(data, len);
        if (wifi.connected())
            return wifi.write(data, len);
#ifdef USE_GSM
        if (gsm.connected())
            return gsm.write(data, len);
#endif
    }
    else
    {
        // Выбор по указанному типу
        switch (type)
        {
        case InterfaceType::ETHERNET:
            if (eth.connected())
                return eth.write(data, len);
            break;

        case InterfaceType::WIFI:
            if (wifi.connected())
                return wifi.write(data, len);
            break;

#ifdef USE_GSM
        case InterfaceType::GSM:
            if (gsm.connected())
                return gsm.write(data, len);
            break;
#endif
        default:
            break;
        }
    }

    return 0;
}

int NetManager::read(uint8_t *buf, size_t len, InterfaceType type)
{
    if (type == InterfaceType::NONE)
    {
        // Выбор по приоритету доступности данных
        if (eth.available())
            return eth.read(buf, len);
        if (wifi.available())
            return wifi.read(buf, len);
#ifdef USE_GSM
        if (gsm.available())
            return gsm.read(buf, len);
#endif
    }
    else
    {
        // Выбор по указанному типу
        switch (type)
        {
        case InterfaceType::ETHERNET:
            if (eth.available())
                return eth.read(buf, len);
            break;

        case InterfaceType::WIFI:
            if (wifi.available())
                return wifi.read(buf, len);
            break;

#ifdef USE_GSM
        case InterfaceType::GSM:
            if (gsm.available())
                return gsm.read(buf, len);
            break;
#endif
        default:
            break;
        }
    }

    return 0;
}

bool NetManager::available(InterfaceType type)
{
    if (type == InterfaceType::NONE)
    {
        // Проверка всех доступных интерфейсов
        return eth.available() || wifi.available()
#ifdef USE_GSM
               || gsm.available()
#endif
            ;
    }
    else
    {
        // Проверка конкретного интерфейса
        switch (type)
        {
        case InterfaceType::ETHERNET:
            return eth.available();

        case InterfaceType::WIFI:
            return wifi.available();

#ifdef USE_GSM
        case InterfaceType::GSM:
            return gsm.available();
#endif
        default:
            return false;
        }
    }
}

void NetManager::stop(InterfaceType type)
{
    if (type == InterfaceType::NONE)
    {
        // Останавливаем все интерфейсы
        eth.stop();
        wifi.stop();
#ifdef USE_GSM
        gsm.stop();
#endif
    }
    else
    {
        // Останавливаем конкретный интерфейс
        switch (type)
        {
        case InterfaceType::ETHERNET:
            eth.stop();
            break;

        case InterfaceType::WIFI:
            wifi.stop();
            break;

#ifdef USE_GSM
        case InterfaceType::GSM:
            gsm.stop();
            break;
#endif
        default:
            break;
        }
    }
}

NetManager::InterfaceType NetManager::current()
{
    if (eth.connected())
        return InterfaceType::ETHERNET;
    if (wifi.connected())
        return InterfaceType::WIFI;
#ifdef USE_GSM
    if (gsm.connected())
        return InterfaceType::GSM;
#endif
    return InterfaceType::NONE;
}

WiFiClient &NetManager::getWifiClient()
{
    return wifi;
};
WiFiClientSecure &NetManager::getWifiClientSecure()
{
    return wifiSecure;
};
EthernetClient &NetManager::getEthernetClient()
{
    return eth;
};
ESP_SSLClient &NetManager::getEthernetClientSecure()
{
    return ssl_client;
};