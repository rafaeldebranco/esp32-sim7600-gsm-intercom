#ifndef CONFIG_H
#define CONFIG_H

// Configurações do SIM7600
#define MODEM_TX             27
#define MODEM_RX             26
#define MODEM_PWRKEY         4
#define MODEM_DTR            32
#define MODEM_RI             33
#define MODEM_FLIGHT         25
#define MODEM_STATUS         34

// Configurações do Botão de Interfone
#define BUTTON_PIN           14  // GPIO para o botão (com pull-up interno ou externo)

// Número de telefone de destino (formato internacional)
#define TARGET_PHONE_NUMBER  "+5511999999999"

// Velocidade da Serial
#define SERIAL_BAUD          115200
#define MODEM_BAUD           115200

#endif
