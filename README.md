# Interfone GSM com ESP32 e SIM7600

Este projeto implementa um sistema de interfone GSM utilizando um microcontrolador **ESP32** e o módulo LTE/GSM **SIM7600**. O sistema permite realizar uma chamada de voz para um número pré-definido ao pressionar um botão físico.

## 🚀 Funcionalidades

- Chamada de voz automática para número configurado.
- Suporte a redes 4G LTE/3G/2G (dependendo do módulo SIM7600).
- Controle de chamada (Ligar/Desligar) via botão físico.
- Integração com a biblioteca **TinyGSM**.

## 🛠️ Hardware Necessário

| Componente | Descrição |
| :--- | :--- |
| **ESP32** | Placa de desenvolvimento (ex: ESP32 DevKit V1) |
| **Módulo SIM7600** | Módulo GSM/LTE com suporte a chamadas de voz |
| **Botão Push** | Para acionamento do interfone |
| **Antena GSM** | Adequada para a frequência local |
| **Fonte de Alimentação** | 5V/2A (Recomendado para picos de corrente do GSM) |

## 📌 Conexões (Pinout)

| SIM7600 | ESP32 | Descrição |
| :--- | :--- | :--- |
| **TX** | GPIO 26 | UART RX do ESP32 |
| **RX** | GPIO 27 | UART TX do ESP32 |
| **PWRKEY** | GPIO 4 | Controle de ligar/desligar |
| **GND** | GND | Terra comum |
| **BUTTON** | GPIO 14 | Botão de acionamento |

## 💻 Configuração do Software

1. Instale o [Visual Studio Code](https://code.visualstudio.com/) e a extensão [PlatformIO](https://platformio.org/).
2. Clone este repositório ou baixe os arquivos.
3. Abra a pasta do projeto no PlatformIO.
4. No arquivo `include/config.h`, altere o número de telefone de destino:
   ```cpp
   #define TARGET_PHONE_NUMBER "+5511999999999"
   ```
5. Compile e faça o upload para o ESP32.

## 📦 Bibliotecas Utilizadas

- [TinyGSM](https://github.com/vshymanskyy/TinyGSM)
- [StreamDebugger](https://github.com/vshymanskyy/StreamDebugger) (opcional para debug)

## 📄 Licença

Este projeto está sob a licença MIT. Veja o arquivo [LICENSE](LICENSE) para mais detalhes.
