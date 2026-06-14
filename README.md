# Menu Interativo com OLED e Mini-Jogos

Este projeto é uma aplicação robusta desenvolvida para o Raspberry Pi Pico (C/C++ SDK) que cria um menu interativo em um display OLED controlado por um Joystick. Ele apresenta múltiplas funcionalidades, desde simulações de hardware até mini-jogos.

## 🕹️ Funcionalidades (Menu)
1. **Joystick LED:** Controle a intensidade de LEDs via PWM baseado na posição do joystick.
2. **LED PWM:** Demonstração de *fading* contínuo de um LED via PWM.
3. **BUZZER Star Wars:** Toca a marcha imperial utilizando o Buzzer.
4. **Snake Game:** O clássico jogo da cobrinha renderizado no display OLED!
5. **Drawing Canvas:** Tela de desenho interativa usando o joystick.
6. **RGB Light Show:** Show de luzes sincronizadas no LED RGB.
7. **Music Player:** Um reprodutor de tons simples.
8. **Reaction Game:** Jogo de tempo de reação para testar seus reflexos.

## 🔌 Pinos Utilizados (GPIO)
- **Display OLED I2C SDA:** GPIO 14
- **Display OLED I2C SCL:** GPIO 15
- **Joystick X (ADC):** GPIO 27
- **Joystick Y (ADC):** GPIO 26
- **Joystick Botão (SW):** GPIO 22
- **LED RGB (Azul):** GPIO 13
- **LED RGB (Vermelho):** GPIO 11
- **LED PWM:** GPIO 12
- **Buzzer:** GPIO 21

## 🛠️ Como compilar e executar
1. Certifique-se de ter o **Raspberry Pi Pico SDK** configurado.
2. Na pasta do projeto, existe um script `compilar.ps1`. Você pode usá-lo para facilitar a compilação:
   ```powershell
   .\compilar.ps1
   ```
3. Alternativamente, compile manualmente criando a pasta `build` e usando o CMake e o Make/Ninja.
4. Envie o arquivo gerado para o Pico segurando o botão BOOTSEL.
