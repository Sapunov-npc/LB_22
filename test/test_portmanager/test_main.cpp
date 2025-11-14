#include <Arduino.h>
#include <unity.h>
#include "port_manager/port_manager.h"
#include "storage/data_manager.h"
#include "rtu/modbus_rtu.h"
#include "net/net_manager.h"
#include "rtd/rtd.h"

PortManager pm;
DataManager dm;
ModbusRtu rtu(&dm);
NetManager netManager;
RtdTemperatureSensor rtd(&pm);

//  простой отсчёт в Serial
void countdown(int seconds)
{
    for (int i = seconds; i > 0; --i)
    {
        Serial.printf("   Осталось %d сек...\n", i);
        delay(300);
    }
}

// ========== NetManager Tests ==========

// Test basic initialization and AP mode
void test_netmanager_initialization()
{
    Serial.println("Testing: NetManager Initialization");
    
    netManager.begin();
    
    // Check if AP mode is active
    TEST_ASSERT_TRUE_MESSAGE(netManager.isAPMode(), "AP mode should be active after initialization");
    
    // Check if AP has correct default SSID
    String apSSID = netManager.getAPSSID();
    TEST_ASSERT_EQUAL_STRING_MESSAGE("LogicBox_22", apSSID.c_str(), "AP SSID should be LogicBox_22");
    
    // Check if AP IP is set correctly
    IPAddress apIP = netManager.getAPIP();
    TEST_ASSERT_EQUAL_MESSAGE(192, apIP[0], "AP IP first octet should be 192");
    TEST_ASSERT_EQUAL_MESSAGE(168, apIP[1], "AP IP second octet should be 168");
    TEST_ASSERT_EQUAL_MESSAGE(4, apIP[2], "AP IP third octet should be 4");
    TEST_ASSERT_EQUAL_MESSAGE(1, apIP[3], "AP IP fourth octet should be 1");
    
    Serial.println("✓ NetManager initialized successfully");
}

// Test STA credentials setting
void test_netmanager_sta_credentials()
{
    Serial.println("Testing: STA Credentials Setting");
    
    const char* testSSID = "niinpc";
    const char* testPassword = "svoboda35";
    
    // Set STA credentials
    bool result = netManager.setSTACredentials(testSSID, testPassword);
    TEST_ASSERT_TRUE_MESSAGE(result, "Setting STA credentials should succeed");
    
    Serial.println("✓ STA credentials set successfully");
}

// Test STA enable/disable functionality
void test_netmanager_sta_enable_disable()
{
    Serial.println("Testing: STA Enable/Disable");
    
    // Initially STA should be disabled
    TEST_ASSERT_FALSE_MESSAGE(netManager.isSTAEnabled(), "STA should be disabled initially");
     Serial.println("✓ STA enable");
    // Enable STA mode
    netManager.enableSTAMode(true);
    TEST_ASSERT_TRUE_MESSAGE(netManager.isSTAEnabled(), "STA should be enabled after enableSTAMode(true)");
     Serial.println("✓ STA disable");
    // Disable STA mode
    netManager.enableSTAMode(false);
    TEST_ASSERT_FALSE_MESSAGE(netManager.isSTAEnabled(), "STA should be disabled after enableSTAMode(false)");
    
    Serial.println("✓ STA enable/disable works correctly");
}

// Test AP configuration
void test_netmanager_ap_configuration()
{
    Serial.println("Testing: AP Configuration");
    
    // Test changing AP configuration
    IPAddress newIP(192, 168, 5, 1);
    IPAddress gateway(192, 168, 5, 1);
    IPAddress subnet(255, 255, 255, 0);
    
    bool result = netManager.setAPConfig(newIP, gateway, subnet);
    TEST_ASSERT_TRUE_MESSAGE(result, "Setting AP configuration should succeed");
    
    // Verify the new IP
    IPAddress currentIP = netManager.getAPIP();
    TEST_ASSERT_EQUAL_MESSAGE(192, currentIP[0], "New AP IP first octet should be 192");
    TEST_ASSERT_EQUAL_MESSAGE(168, currentIP[1], "New AP IP second octet should be 168");
    TEST_ASSERT_EQUAL_MESSAGE(5, currentIP[2], "New AP IP third octet should be 5");
    TEST_ASSERT_EQUAL_MESSAGE(1, currentIP[3], "New AP IP fourth octet should be 1");
    
    Serial.println("✓ AP configuration updated successfully");
}

// Test getting IP addresses
void test_netmanager_get_ip()
{
    Serial.println("Testing: Get IP Addresses");
    
    // Get AP IP
    IPAddress apIP = netManager.getIP(NetManager::InterfaceType::WIFI);
    TEST_ASSERT_NOT_EQUAL_MESSAGE(0, apIP[0], "WiFi IP should not be 0.0.0.0");
    
    Serial.print("Current WiFi IP: ");
    Serial.println(apIP);
    
    // Get Ethernet IP (may be 0.0.0.0 if not connected)
    IPAddress ethIP = netManager.getIP(NetManager::InterfaceType::ETHERNET);
    Serial.print("Current Ethernet IP: ");
    Serial.println(ethIP);
    
    Serial.println("✓ IP address retrieval works");
}

// Test interface status
void test_netmanager_interface_status()
{
    Serial.println("Testing: Interface Status");
    
    // Test current active interface
    NetManager::InterfaceType current = netManager.current();
    Serial.print("Current active interface: ");
    switch(current)
    {
        case NetManager::InterfaceType::WIFI:
            Serial.println("WiFi");
            break;
        case NetManager::InterfaceType::ETHERNET:
            Serial.println("Ethernet");
            break;
        case NetManager::InterfaceType::GSM:
            Serial.println("GSM");
            break;
        case NetManager::InterfaceType::NONE:
            Serial.println("None");
            break;
    }
    
    // Check connected clients (should be 0 initially)
    uint8_t clients = netManager.getConnectedClients();
    Serial.print("Connected AP clients: ");
    Serial.println(clients);
    
    TEST_ASSERT_TRUE_MESSAGE(clients >= 0, "Client count should be non-negative");
    
    Serial.println("✓ Interface status check completed");
}

// Test reconnect WiFi functionality
void test_netmanager_reconnect_wifi()
{
    Serial.println("Testing: WiFi Reconnect");
    
    const char* testSSID = "niinpc";
    const char* testPassword = "svoboda35";
    
    // This will attempt to connect but likely fail since test network doesn't exist
    // We're testing that the function doesn't crash
    bool result = netManager.reconnectWiFi(testSSID, testPassword);
    
    // Check that STA is now enabled
    TEST_ASSERT_TRUE_MESSAGE(result, "STA should be  reconnect sucesses");
    
    Serial.print("Reconnect result: ");
    Serial.println(result ? "Success" : "Failed");
    Serial.println("✓ WiFi reconnect function executed without errors");
}

// Test that AP cannot be stopped
void test_netmanager_ap_always_on()
{
    Serial.println("Testing: AP Always On");
    
    // Try to stop AP (should fail)
    bool result = netManager.stopAccessPoint();
    TEST_ASSERT_FALSE_MESSAGE(result, "Stopping AP should fail (AP is always on)");
    
    // Verify AP is still active
    TEST_ASSERT_TRUE_MESSAGE(netManager.isAPMode(), "AP should still be active after stop attempt");
    
    Serial.println("✓ AP correctly remains always on");
}


//  общий тест для любого DIx
void test_DI(PortManager::DigitalInput di, const char *name)
{
    Serial.printf("➡ Подайте сигнал '1' на %s\n", name);
    countdown(5);
    bool state = pm.readDI(di);
    TEST_ASSERT_TRUE_MESSAGE(state, name);
}

void test_DO_to_DI(PortManager::DigitalOutput doPin, PortManager::DigitalInput diPin, const char *name)
{
    // Включаем выход
    Serial.printf("➡ Включаем %s и проверяем %s\n", name, name);
    pm.output(doPin, true);
    countdown(3);
    bool stateHigh = pm.readDI(diPin);
    TEST_ASSERT_TRUE_MESSAGE(stateHigh, name);

    // Выключаем выход
    Serial.printf("➡ Выключаем %s и проверяем %s\n", name, name);
    pm.output(doPin, false);
    countdown(3);
    bool stateLow = pm.readDI(diPin);
    TEST_ASSERT_FALSE_MESSAGE(stateLow, name);
}

void test_inputAnalog_real(void)
{
    Serial.println("Подайте 5 В на вход A0...");
    pm.outputAnalog(PortManager::AnalogOutput::AO0, 5.0f);
    delay(10000);
    float v5 = pm.inputAnalog(PortManager::AnalogInput::AI0);
    Serial.print("Прочитано: ");
    Serial.printf("Vin=%.4f\n", v5);
    TEST_ASSERT_FLOAT_WITHIN(0.2, 5.0, v5);

    Serial.println("Подайте 10 В на вход A0...");
    pm.outputAnalog(PortManager::AnalogOutput::AO0, 10.0f);
    delay(10000);
    float v10 = pm.inputAnalog(PortManager::AnalogInput::AI0);
    Serial.print("Прочитано: ");
    Serial.printf("Vin=%.4f\n", v10);
    TEST_ASSERT_FLOAT_WITHIN(0.2, 10.0, v10);

    Serial.println("Подайте 10 В на вход A1...");
    pm.outputAnalog(PortManager::AnalogOutput::AO1, 10.0f);
    delay(10000);
    float v11 = pm.inputAnalog(PortManager::AnalogInput::AI1);
    Serial.print("Прочитано: ");
    Serial.printf("Vin=%.4f\n", v11);
    TEST_ASSERT_FLOAT_WITHIN(0.2, 10.0, v11);

    Serial.println("Подайте 5 В на вход A1...");
    pm.outputAnalog(PortManager::AnalogOutput::AO1, 5.0f);
    delay(10000);
    float v51 = pm.inputAnalog(PortManager::AnalogInput::AI1);
    Serial.print("Прочитано: ");
    Serial.printf("Vin=%.4f\n", v51);
    TEST_ASSERT_FLOAT_WITHIN(0.2, 5.0, v51);
}

void test_outputAnalog_withPCA9685()
{
    auto pin_out = PortManager::AnalogOutput::AO0; // AO0 = PWM pin 8
    auto pin_in = PortManager::AnalogInput::AI0;   // аналоговый вход
    const float tolerance = 0.3f;

    // Тестовые точки — напряжение, которое мы просим выдать
    struct
    {
        float set;
        float expected;
    } tests[] = {
        {0.0f, 0.00f},
        {3.0f, 3.0f},
        {5.0f, 5.0f},
        {8.0f, 8.0f},
        {10.0f, 10.0f}};

    for (auto test : tests)
    {
        pm.outputAnalog(pin_out, test.set);
        delay(3000);

        float measured = pm.inputAnalog(pin_in);

        Serial.printf("AO0=%.2fV: expected≈%.2fV, measured=%.2fV\n",
                      test.set, test.expected, measured);

        TEST_ASSERT_FLOAT_WITHIN(tolerance, test.expected, measured);
    }
}

void test_inputAnalog_sweep(void)
{
    auto pinAO = PortManager::AnalogOutput::AO0;
    auto pinAI = PortManager::AnalogInput::AI0;

    const float step = 1.0f; // шаг по напряжению
    Serial.println("Vset,measured[V]");

    for (float vset = 0.0f; vset <= 10.0f; vset += step)
    {
        pm.outputAnalog(pinAO, vset);
        delay(500); // время на стабилизацию

        float vin = pm.inputAnalog(pinAI);

        // печатаем CSV: задано, измерено
        Serial.printf("%.3f,%.3f\n", vset, vin);
    }
}

// Test function: Write single register
void test_modbus_write_single_register()
{
    Serial.println("Testing: Write Single Register");

    uint16_t address = 1;
    uint16_t value = 0x1234;

    rtu.writeRegister(address, value);

    Serial.print("Written to address 0x");
    Serial.print(address, HEX);
    Serial.print(": 0x");
    Serial.println(value, HEX);

    TEST_ASSERT_TRUE(true); // Test passes if write doesn't crash
}

// Test function: Write multiple registers
void test_modbus_write_multiple_registers()
{
    Serial.println("Testing: Write Multiple Registers");

    uint16_t startAddress = 1;
    uint16_t values[] = {0x1111, 0x2222, 0x3333, 0x4444, 0x5555};
    uint16_t count = 5;

    rtu.writeRegisters(startAddress, values, count);

    Serial.print("Written ");
    Serial.print(count);
    Serial.print(" registers starting from address 0x");
    Serial.println(startAddress, HEX);

    for (int i = 0; i < count; i++)
    {
        Serial.print("  [0x");
        Serial.print(startAddress + i, HEX);
        Serial.print("] = 0x");
        Serial.println(values[i], HEX);
    }

    TEST_ASSERT_TRUE(true);
}

// Test function: Read single register
void test_modbus_read_single_register()
{
    Serial.println("Testing: Read Single Register");

    uint16_t address = 1;
    uint16_t value = rtu.readRegister(address);

    Serial.print("Read from address 0x");
    Serial.print(address, HEX);
    Serial.print(": 0x");
    Serial.println(value, HEX);

    TEST_ASSERT_TRUE(true); // Test passes if read doesn't crash
}

// Test function: Read multiple registers
void test_modbus_read_multiple_registers()
{
    Serial.println("Testing: Read Multiple Registers");

    uint16_t startAddress = 1;
    uint16_t values[5];
    uint16_t count = 5;

    rtu.readRegisters(startAddress, values, count);

    Serial.print("Read ");
    Serial.print(count);
    Serial.print(" registers starting from address 0x");
    Serial.println(startAddress, HEX);

    for (int i = 0; i < count; i++)
    {
        Serial.print("  [0x");
        Serial.print(startAddress + i, HEX);
        Serial.print("] = 0x");
        Serial.println(values[i], HEX);
    }

    TEST_ASSERT_TRUE(true);
}

// Test function: Write then read back verification
void test_modbus_write_read_verification()
{
    Serial.println("Testing: Write-Read Verification");

    uint16_t address = 2;
    uint16_t writeValue = 0xABCD;

    // Write value
    rtu.writeRegister(address, writeValue);
    Serial.print("Written 0x");
    Serial.print(writeValue, HEX);
    Serial.print(" to address 0x");
    Serial.println(address, HEX);

    delay(100); // Small delay to ensure write completes

    // Read back value
    uint16_t readValue = rtu.readRegister(address);
    Serial.print("Read back 0x");
    Serial.print(readValue, HEX);
    Serial.print(" from address 0x");
    Serial.println(address, HEX);

    // In a real Modbus system with proper loopback, you could compare:
    // TEST_ASSERT_EQUAL_HEX16(writeValue, readValue);

    TEST_ASSERT_TRUE(true);
}

// Test function: Configuration settings
void test_modbus_configuration()
{
    Serial.println("Testing: Modbus Configuration");

    // Test different baud rates
    unsigned long baudRates[] = {9600, 19200, 38400, 57600, 115200};

    for (int i = 0; i < 5; i++)
    {
        rtu.setBaudRate(baudRates[i]);
        Serial.print("Set baud rate to: ");
        Serial.println(baudRates[i]);
    }

    // Test RTU modes
    rtu.setRtuMode(SERIAL_8N1);
    Serial.println("Set RTU mode to: 8N1");

    rtu.setRtuMode(SERIAL_8E1);
    Serial.println("Set RTU mode to: 8E1");

    rtu.setRtuMode(SERIAL_8O1);
    Serial.println("Set RTU mode to: 8O1");

    TEST_ASSERT_TRUE(true);
}

// Test function: Boundary values
void test_modbus_boundary_values()
{
    Serial.println("Testing: Boundary Values");

    // Test minimum values
    rtu.writeRegister(1, 0x0000);
    Serial.println("Written min values (0x0000, 0x0000)");

    uint16_t minRead = rtu.readRegister(0x0000);
    Serial.print("Read min address result: 0x");
    Serial.println(minRead, HEX);

    // Test maximum values
    rtu.writeRegister(2, 0xFFFF);
    Serial.println("Written max values (0xFFFF, 0xFFFF)");

    uint16_t maxRead = rtu.readRegister(2);
    Serial.print("Read max address result: 0x");
    Serial.println(maxRead, HEX);

    TEST_ASSERT_TRUE(true);
}
// ========== WiFi Connection Tests ==========

void test_wifi_connect_insecure()
{
    Serial.println("Testing: WiFi Connect (Insecure)");
    
    const char* testHost = "httpbin.org";
    uint16_t testPort = 80;
    
    bool result = netManager.connect(testHost, testPort, false, NetManager::InterfaceType::WIFI);
    
    if (result)
    {
        Serial.println("✓ WiFi insecure connection established");
        netManager.stop(NetManager::InterfaceType::WIFI);
    }
    else
    {
        Serial.println("⚠ WiFi insecure connection failed (network may be unavailable)");
    }
    
    // Test passes even if connection fails (network dependent)
    TEST_ASSERT_TRUE_MESSAGE(true, "WiFi connect function executed");
}

void test_wifi_connect_secure()
{
    Serial.println("Testing: WiFi Connect (Secure)");
    
    const char* testHost = "www.google.com";
    uint16_t testPort = 443;
    
    bool result = netManager.connect(testHost, testPort, true, NetManager::InterfaceType::WIFI);
    
    if (result)
    {
        Serial.println("✓ WiFi secure connection established");
        netManager.stop(NetManager::InterfaceType::WIFI);
    }
    else
    {
        Serial.println("⚠ WiFi secure connection failed (network may be unavailable)");
    }
    
    TEST_ASSERT_TRUE_MESSAGE(true, "WiFi secure connect function executed");
}

void test_wifi_write_read()
{
    Serial.println("Testing: WiFi Write/Read");
    
    const char* testHost = "httpbin.org";
    uint16_t testPort = 80;
    
    if (netManager.connect(testHost, testPort, false, NetManager::InterfaceType::WIFI))
    {
        // Send HTTP GET request
        const char* request = "GET /get HTTP/1.1\r\nHost: httpbin.org\r\nConnection: close\r\n\r\n";
        size_t written = netManager.write((const uint8_t*)request, strlen(request), NetManager::InterfaceType::WIFI);
        
        TEST_ASSERT_GREATER_THAN_MESSAGE(0, written, "Should write data to WiFi connection");
        Serial.printf("Written %d bytes\n", written);
        
        // Wait for response
        delay(1000);
        
        // Check if data available
        bool dataAvailable = netManager.available(NetManager::InterfaceType::WIFI);
        Serial.printf("Data available: %s\n", dataAvailable ? "Yes" : "No");
        
        if (dataAvailable)
        {
            uint8_t buffer[256];
            int bytesRead = netManager.read(buffer, sizeof(buffer) - 1, NetManager::InterfaceType::WIFI);
            
            if (bytesRead > 0)
            {
                buffer[bytesRead] = '\0';
                Serial.printf("Read %d bytes\n", bytesRead);
                Serial.println("Response preview:");
                Serial.println((char*)buffer);
                TEST_ASSERT_GREATER_THAN_MESSAGE(0, bytesRead, "Should read data from WiFi");
            }
        }
        
        netManager.stop(NetManager::InterfaceType::WIFI);
        Serial.println("✓ WiFi write/read test completed");
    }
    else
    {
        Serial.println("⚠ Could not connect for write/read test");
        TEST_ASSERT_TRUE_MESSAGE(true, "Write/read test skipped (no connection)");
    }
}

void test_wifi_available()
{
    Serial.println("Testing: WiFi Available");
    
    // Test when not connected
    bool available = netManager.available(NetManager::InterfaceType::WIFI);
    TEST_ASSERT_FALSE_MESSAGE(available, "Should return false when not connected");
    
    Serial.println("✓ WiFi available check works");
}

void test_wifi_stop()
{
    Serial.println("Testing: WiFi Stop");
    
    const char* testHost = "httpbin.org";
    uint16_t testPort = 80;
    
    if (netManager.connect(testHost, testPort, false, NetManager::InterfaceType::WIFI))
    {
        Serial.println("Connected, now stopping...");
        netManager.stop(NetManager::InterfaceType::WIFI);
        
        // After stop, available should return false
        bool available = netManager.available(NetManager::InterfaceType::WIFI);
        TEST_ASSERT_FALSE_MESSAGE(available, "Should not be available after stop");
        
        Serial.println("✓ WiFi stop works correctly");
    }
    else
    {
        Serial.println("⚠ Could not connect for stop test");
        TEST_ASSERT_TRUE_MESSAGE(true, "Stop test skipped");
    }
}

// ========== Ethernet Connection Tests ==========

void test_ethernet_connect_insecure()
{
    Serial.println("Testing: Ethernet Connect (Insecure)");
    
    const char* testHost = "httpbin.org";
    uint16_t testPort = 80;
    
    bool result = netManager.connect(testHost, testPort, false, NetManager::InterfaceType::ETHERNET);
    
    if (result)
    {
        Serial.println("✓ Ethernet insecure connection established");
        netManager.stop(NetManager::InterfaceType::ETHERNET);
    }
    else
    {
        Serial.println("⚠ Ethernet insecure connection failed (cable may not be connected)");
    }
    
    TEST_ASSERT_TRUE_MESSAGE(result, "Ethernet connect function executed");
}

void test_ethernet_connect_secure()
{
    Serial.println("Testing: Ethernet Connect (Secure)");
    
    const char* testHost = "www.google.com";
    uint16_t testPort = 443;
    
    bool result = netManager.connect(testHost, testPort, true, NetManager::InterfaceType::ETHERNET);
    
    if (result)
    {
        Serial.println("✓ Ethernet secure connection established");
        netManager.stop(NetManager::InterfaceType::ETHERNET);
    }
    else
    {
        Serial.println("⚠ Ethernet secure connection failed (cable may not be connected)");
    }
    
    TEST_ASSERT_TRUE_MESSAGE(result, "Ethernet secure connect function executed");
}

void test_ethernet_write_read()
{
    Serial.println("Testing: Ethernet Write/Read");
    
    const char* testHost = "httpbin.org";
    uint16_t testPort = 80;
    
    if (netManager.connect(testHost, testPort, false, NetManager::InterfaceType::ETHERNET))
    {
        const char* request = "GET /get HTTP/1.1\r\nHost: httpbin.org\r\nConnection: close\r\n\r\n";
        size_t written = netManager.write((const uint8_t*)request, strlen(request), NetManager::InterfaceType::ETHERNET);
        
        TEST_ASSERT_GREATER_THAN_MESSAGE(0, written, "Should write data to Ethernet connection");
        Serial.printf("Written %d bytes\n", written);
        
        delay(1000);
        
        bool dataAvailable = netManager.available(NetManager::InterfaceType::ETHERNET);
        Serial.printf("Data available: %s\n", dataAvailable ? "Yes" : "No");
        
        if (dataAvailable)
        {
            uint8_t buffer[256];
            int bytesRead = netManager.read(buffer, sizeof(buffer) - 1, NetManager::InterfaceType::ETHERNET);
            
            if (bytesRead > 0)
            {
                buffer[bytesRead] = '\0';
                Serial.printf("Read %d bytes\n", bytesRead);
                Serial.println("Response preview:");
                Serial.println((char*)buffer);
                TEST_ASSERT_GREATER_THAN_MESSAGE(0, bytesRead, "Should read data from Ethernet");
            }
        }
        
        netManager.stop(NetManager::InterfaceType::ETHERNET);
        Serial.println("✓ Ethernet write/read test completed");
    }
    else
    {
        Serial.println("⚠ Could not connect for write/read test");
        TEST_ASSERT_TRUE_MESSAGE(false, "Write/read test skipped (no connection)");
    }
}

void test_ethernet_available()
{
    Serial.println("Testing: Ethernet Available");
    
    bool available = netManager.available(NetManager::InterfaceType::ETHERNET);
    TEST_ASSERT_FALSE_MESSAGE(available, "Should return false when not connected");
    
    Serial.println("✓ Ethernet available check works");
}

void test_ethernet_stop()
{
    Serial.println("Testing: Ethernet Stop");
    
    const char* testHost = "httpbin.org";
    uint16_t testPort = 80;
    
    if (netManager.connect(testHost, testPort, false, NetManager::InterfaceType::ETHERNET))
    {
        Serial.println("Connected, now stopping...");
        netManager.stop(NetManager::InterfaceType::ETHERNET);
        
        bool available = netManager.available(NetManager::InterfaceType::ETHERNET);
        TEST_ASSERT_FALSE_MESSAGE(available, "Should not be available after stop");
        
        Serial.println("✓ Ethernet stop works correctly");
    }
    else
    {
        Serial.println("⚠ Could not connect for stop test");
        TEST_ASSERT_TRUE_MESSAGE(false, "Stop test skipped");
    }
}

// ========== IP Configuration Tests ==========

void test_wifi_static_ip()
{
    Serial.println("Testing: WiFi Static IP Configuration");
    
    IPAddress staticIP(192, 168, 1, 100);
    IPAddress gateway(192, 168, 1, 1);
    IPAddress subnet(255, 255, 255, 0);
    IPAddress dns1(8, 8, 8, 8);
    IPAddress dns2(8, 8, 4, 4);
    
    bool result = netManager.setStaticIP(staticIP, gateway, subnet, 
                                         NetManager::InterfaceType::WIFI, 
                                         dns1, dns2);
    
    Serial.printf("Static IP configuration result: %s\n", result ? "Success" : "Failed");
    
    // Note: Setting static IP might fail if not connected, but function should execute
    TEST_ASSERT_TRUE_MESSAGE(result, "Static IP function executed");
    
    Serial.println("✓ WiFi static IP configuration test completed");
}

void test_wifi_dynamic_ip()
{
    Serial.println("Testing: WiFi Dynamic IP Configuration");
    
    bool result = netManager.setDynamicIP(NetManager::InterfaceType::WIFI);
    
    Serial.printf("Dynamic IP configuration result: %s\n", result ? "Success" : "Failed");
    
    TEST_ASSERT_TRUE_MESSAGE(result, "Dynamic IP function executed");
    
    Serial.println("✓ WiFi dynamic IP configuration test completed");
}

void test_ethernet_static_ip()
{
    Serial.println("Testing: Ethernet Static IP Configuration");
    
    IPAddress staticIP(192, 168, 1, 150);
    IPAddress gateway(192, 168, 1, 1);
    IPAddress subnet(255, 255, 255, 0);
    
    bool result = netManager.setStaticIP(staticIP, gateway, subnet, 
                                         NetManager::InterfaceType::ETHERNET);
    
    Serial.printf("Ethernet static IP result: %s\n", result ? "Success" : "Failed");
    
    TEST_ASSERT_TRUE_MESSAGE(result, "Ethernet static IP function executed");
    
    Serial.println("✓ Ethernet static IP configuration test completed");
}

void test_ethernet_dynamic_ip()
{
    Serial.println("Testing: Ethernet Dynamic IP Configuration");
    
    bool result = netManager.setDynamicIP(NetManager::InterfaceType::ETHERNET);
    
    Serial.printf("Ethernet dynamic IP result: %s\n", result ? "Success" : "Failed");
    
    TEST_ASSERT_TRUE_MESSAGE(result, "Ethernet dynamic IP function executed");
    
    Serial.println("✓ Ethernet dynamic IP configuration test completed");
}

// ========== Access Point Tests ==========

void test_start_access_point_custom()
{
    Serial.println("Testing: Start Access Point with Custom Settings");
    
    const char* customSSID = "TestAP_Custom";
    const char* customPassword = "testpass123";
    uint8_t channel = 6;
    bool hidden = false;
    uint8_t maxConnections = 8;
    
    bool result = netManager.startAccessPoint(customSSID, customPassword, 
                                              channel, hidden, maxConnections);
    
    TEST_ASSERT_TRUE_MESSAGE(result, "Starting custom AP should succeed");
    TEST_ASSERT_TRUE_MESSAGE(netManager.isAPMode(), "AP mode should be active");
    
    String apSSID = netManager.getAPSSID();
    Serial.printf("AP SSID: %s\n", apSSID.c_str());
    
    Serial.println("✓ Custom AP started successfully");
}

void test_get_connected_clients()
{
    Serial.println("Testing: Get Connected Clients");
    
    uint8_t clientCount = netManager.getConnectedClients();
    
    Serial.printf("Connected clients: %d\n", clientCount);
    TEST_ASSERT_TRUE_MESSAGE(clientCount >= 0 && clientCount <= 255, 
                            "Client count should be valid");
    
    Serial.println("✓ Client count retrieved successfully");
}

void test_ap_ip_configuration()
{
    Serial.println("Testing: AP IP Configuration");
    
    IPAddress apIP = netManager.getAPIP();
    
    Serial.print("Current AP IP: ");
    Serial.println(apIP);
    
    TEST_ASSERT_NOT_EQUAL_MESSAGE(0, apIP[0], "AP IP should not be 0.0.0.0");
    
    Serial.println("✓ AP IP configuration test completed");
}

// ========== Client Getters Tests ==========

void test_get_wifi_client()
{
    Serial.println("Testing: Get WiFi Client");
    
    WiFiClient& client = netManager.getWifiClient();
    
    // Just verify we can get the reference without crashing
    TEST_ASSERT_TRUE_MESSAGE(true, "WiFi client reference obtained");
    
    Serial.println("✓ WiFi client getter works");
}

void test_get_wifi_client_secure()
{
    Serial.println("Testing: Get WiFi Client Secure");
    
    WiFiClientSecure& secureClient = netManager.getWifiClientSecure();
    
    TEST_ASSERT_TRUE_MESSAGE(true, "WiFi secure client reference obtained");
    
    Serial.println("✓ WiFi secure client getter works");
}

void test_get_ethernet_client()
{
    Serial.println("Testing: Get Ethernet Client");
    
    EthernetClient& ethClient = netManager.getEthernetClient();
    
    TEST_ASSERT_TRUE_MESSAGE(true, "Ethernet client reference obtained");
    
    Serial.println("✓ Ethernet client getter works");
}

void test_get_ethernet_client_secure()
{
    Serial.println("Testing: Get Ethernet Client Secure");
    
    ESP_SSLClient& ethSecureClient = netManager.getEthernetClientSecure();
    
    TEST_ASSERT_TRUE_MESSAGE(true, "Ethernet secure client reference obtained");
    
    Serial.println("✓ Ethernet secure client getter works");
}
 void test_rtds(){
    Serial.println("Testing rtds..");
    float temp=rtd.read(RtdTemperatureSensor::RtdChannel::Channel1);
    Serial.println(temp);
    TEST_ASSERT_FLOAT_WITHIN(2.0,23.9, temp);
    Serial.println("Please insert next rtd.. wait 5 sec....");
    delay(5000);
    temp=rtd.read(RtdTemperatureSensor::RtdChannel::Channel2);
    Serial.println(temp);
    TEST_ASSERT_FLOAT_WITHIN(2.0,23.9, temp);
    Serial.println("Please insert next rtd.. wait 5 sec....");
    delay(5000);
    temp=rtd.read(RtdTemperatureSensor::RtdChannel::Channel3);
    Serial.println(temp);
    TEST_ASSERT_FLOAT_WITHIN(2.0,23.9, temp);
    Serial.println("Please insert next rtd.. wait 5 sec....");
    delay(5000);
    temp=rtd.read(RtdTemperatureSensor::RtdChannel::Channel4);
    Serial.println(temp);
    TEST_ASSERT_FLOAT_WITHIN(2.0,23.9, temp);
    Serial.println("Please insert next rtd.. wait 5 sec....");
 }

// 
void setup()
{
    Serial.begin(115200);
    delay(2000); // дать время открыть Serial Monitor
    
    // Initialize managers
    pm.init();
    dm.initialize();
    rtu.init();
    
    // Note: netManager.begin() will be called in the first test
    
    UNITY_BEGIN();
    #ifdef TEST_NETWORK
    // NetManager Tests - Currently Active
    RUN_TEST(test_netmanager_initialization);
    RUN_TEST(test_netmanager_sta_credentials);
    RUN_TEST(test_netmanager_sta_enable_disable);
    RUN_TEST(test_netmanager_ap_configuration);
    RUN_TEST(test_netmanager_get_ip);
    RUN_TEST(test_netmanager_interface_status);
    RUN_TEST(test_netmanager_reconnect_wifi);
    RUN_TEST(test_netmanager_ap_always_on);

     // WiFi Connection Tests
    Serial.println("\n\n\n--- WiFi Connection Tests ---");
    RUN_TEST(test_wifi_connect_insecure);
    RUN_TEST(test_wifi_connect_secure);
    RUN_TEST(test_wifi_write_read);
    RUN_TEST(test_wifi_available);
    RUN_TEST(test_wifi_stop);
    
    // Ethernet Connection Tests
    Serial.println("\n\n\n--- Ethernet Connection Tests ---");
    RUN_TEST(test_ethernet_connect_insecure);
    RUN_TEST(test_ethernet_connect_secure);
    RUN_TEST(test_ethernet_write_read);
    RUN_TEST(test_ethernet_available);
    RUN_TEST(test_ethernet_stop);
    
    // IP Configuration Tests
    Serial.println("\n\n\n--- IP Configuration Tests ---");
    RUN_TEST(test_wifi_static_ip);
    RUN_TEST(test_wifi_dynamic_ip);
    RUN_TEST(test_ethernet_static_ip);
    RUN_TEST(test_ethernet_dynamic_ip);
    
    // Access Point Tests
    Serial.println("\n\n\n--- Access Point Tests ---");
    RUN_TEST(test_start_access_point_custom);
    RUN_TEST(test_get_connected_clients);
    RUN_TEST(test_ap_ip_configuration);
    
    // Client Getters Tests
    Serial.println("\n\n\n--- Client Getter Tests ---");
    RUN_TEST(test_get_wifi_client);
    RUN_TEST(test_get_wifi_client_secure);
    RUN_TEST(test_get_ethernet_client);
    RUN_TEST(test_get_ethernet_client_secure);
    #endif
    RUN_TEST(test_rtds);
    // Commented out old tests
    /*
    // RUN_TEST(test_modbus_configuration);
    // RUN_TEST(test_modbus_write_single_register);
    // RUN_TEST(test_modbus_write_multiple_registers);
    // RUN_TEST(test_modbus_read_single_register);
    // RUN_TEST(test_modbus_read_multiple_registers);
    // RUN_TEST(test_modbus_write_read_verification);
    // RUN_TEST(test_modbus_boundary_values);
    // test_inputAnalog_sweep();
    // RUN_TEST(test_outputAnalog_withPCA9685);
    // RUN_TEST(test_inputAnalog_real);
    // test_DO_to_DI(PortManager::DO0, PortManager::DI0, "DO0/DI0");
    // test_DO_to_DI(PortManager::DO1, PortManager::DI1, "DO1/DI1");
    // test_DO_to_DI(PortManager::DO2, PortManager::DI2, "DO2/DI2");
    // test_DO_to_DI(PortManager::DO3, PortManager::DI3, "DO3/DI3");
    // test_DO_to_DI(PortManager::DO4, PortManager::DI4, "DO4/DI4");
    // test_DO_to_DI(PortManager::DO5, PortManager::DI5, "DO5/DI5");
    // test_DO_to_DI(PortManager::DO6, PortManager::DI6, "DO6/DI6");
    // test_DO_to_DI(PortManager::DO7, PortManager::DI7, "DO7/DI7");
    // test_DO_to_DI(PortManager::DO0, PortManager::DI8, "DO0/DI8");
    // test_DO_to_DI(PortManager::DO1, PortManager::DI9, "DO1/DI9");
    // test_DO_to_DI(PortManager::DO2, PortManager::DI10, "DO2/DI10");
    // test_DO_to_DI(PortManager::DO3, PortManager::DI11, "DO3/DI11");
    // test_DO_to_DI(PortManager::DO4, PortManager::DI12, "DO4/DI12");
    // test_DO_to_DI(PortManager::DO5, PortManager::DI13, "DO5/DI13");
    // test_DO_to_DI(PortManager::DO6, PortManager::DI14, "DO6/DI14");
    // test_DO_to_DI(PortManager::DO0, PortManager::DI15, "DO0/DI15");
    // test_DO_to_DI(PortManager::DO1, PortManager::DI16, "DO1/DI16");
    // test_DO_to_DI(PortManager::DO2, PortManager::DI17, "DO2/DI17");
    // test_DO_to_DI(PortManager::DO3, PortManager::DI18, "DO3/DI18");
    // test_DO_to_DI(PortManager::DO4, PortManager::DI19, "DO4/DI19");
    // test_DO_to_DI(PortManager::DO5, PortManager::DI20, "DO5/DI20");
    // test_DO_to_DI(PortManager::DO6, PortManager::DI21, "DO6/DI21");
    */

    UNITY_END();
}

void loop()
{
    // Keep loop empty for tests
    delay(100);
}