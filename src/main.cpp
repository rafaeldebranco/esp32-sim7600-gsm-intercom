#define TINY_GSM_MODEM_SIM7600
#include <Arduino.h>
#include "config.h"

// Opcional: Para ver o log de comandos AT no monitor serial
// #define DUMP_AT_COMMANDS
#ifdef DUMP_AT_COMMANDS
  #include <StreamDebugger.h>
  StreamDebugger debugger(SerialAT, Serial);
  TinyGsm modem(debugger);
#else
  #include <TinyGsmClient.h>
#endif

HardwareSerial SerialAT(2);
TinyGsm modem(SerialAT);

bool isCalling = false;
unsigned long lastButtonPress = 0;
const unsigned long debounceDelay = 500;

void setupModem() {
    pinMode(MODEM_PWRKEY, OUTPUT);
    pinMode(MODEM_FLIGHT, OUTPUT);
    
    // Pulso no PWRKEY para ligar o módulo
    digitalWrite(MODEM_FLIGHT, LOW); // Garante que não está em modo avião
    digitalWrite(MODEM_PWRKEY, LOW);
    delay(100);
    digitalWrite(MODEM_PWRKEY, HIGH);
    delay(1000);
    digitalWrite(MODEM_PWRKEY, LOW);
    
    Serial.println("Inicializando modem...");
    SerialAT.begin(MODEM_BAUD, SERIAL_8N1, MODEM_RX, MODEM_TX);
    delay(3000);
    
    String modemInfo = modem.getModemInfo();
    Serial.print("Modem Info: ");
    Serial.println(modemInfo);
}

void makeCall() {
    Serial.print("Iniciando chamada para: ");
    Serial.println(TARGET_PHONE_NUMBER);
    
    // Comando AT para discar
    bool res = modem.callNumber(TARGET_PHONE_NUMBER);
    
    if (res) {
        Serial.println("Chamada em curso...");
        isCalling = true;
    } else {
        Serial.println("Falha ao iniciar chamada.");
    }
}

void checkCallStatus() {
    if (isCalling) {
        // Verifica se a chamada ainda está ativa
        // Nota: O TinyGSM pode ter limitações para detectar o fim da chamada de voz automaticamente no SIM7600
        // dependendo da implementação. Aqui usamos um check básico.
        RegStatus status = modem.getRegistrationStatus();
        if (status == REG_NO_NETWORK) {
            Serial.println("Perda de sinal, encerrando log de chamada.");
            isCalling = false;
        }
    }
}

void setup() {
    Serial.begin(SERIAL_BAUD);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    
    setupModem();
    
    Serial.println("Interfone GSM pronto. Pressione o botão para chamar.");
}

void loop() {
    int buttonState = digitalRead(BUTTON_PIN);
    
    // Lógica de acionamento do botão (Low quando pressionado devido ao PULLUP)
    if (buttonState == LOW && (millis() - lastButtonPress > debounceDelay)) {
        lastButtonPress = millis();
        
        if (!isCalling) {
            makeCall();
        } else {
            Serial.println("Encerrando chamada atual...");
            modem.callHangup();
            isCalling = false;
        }
    }
    
    // Mantém o modem processando se necessário
    checkCallStatus();
    
    // Pequeno delay para estabilidade
    delay(100);
}
