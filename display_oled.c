#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "inc/ssd1306.h"
#include "hardware/i2c.h"
#include "hardware/adc.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

// Definições para o OLED e Joystick
const uint I2C_SDA = 14;
const uint I2C_SCL = 15;
const uint JOYSTICK_X_PIN = 27;
const uint JOYSTICK_Y_PIN = 26;
const uint JOYSTICK_BTN_PIN = 22;
const uint SW = 22;

#define MENU_ITEMS 8
#define VISIBLE_ITEMS 3  // Número de itens visíveis no OLED

char *menu[MENU_ITEMS] = {
    "Joystick LED",
    "LED PWM",
    "BUZZER Star Wars",
    "Snake Game",
    "Drawing Canvas",
    "RGB Light Show",
    "Music Player",
    "Reaction Game"
};

char *messages[MENU_ITEMS] = {
    "Mova o joystick",
    "Observe o LED",
    "Escute",
    "Jogue!",
    "Desenhe!",
    "Veja as luzes",
    "Escolha musica",
    "Teste reflexo"
};

int selected_item = 0;
int scroll_offset = 0;  // Offset para scroll do menu
int in_message_screen = 0;
int menu_state = 1; // Adicionar variável para controlar o estado do menu

// Definições para o joystick LED
const int VRX = 26;
const int VRY = 27;
const int ADC_CHANNEL_0 = 0;
const int ADC_CHANNEL_1 = 1;

const int LED_B = 13;
const int LED_R = 11;
const float DIVIDER_PWM = 16.0;
const uint16_t PERIOD = 4096;
uint16_t led_b_level, led_r_level = 100;
uint slice_led_b, slice_led_r;

// Definições para o LED PWM
const uint LED = 12;
const float DIVIDER_PWM_LED = 16.0;
const uint16_t PERIOD_LED = 2000;
const uint16_t LED_STEP = 100;
uint16_t led_level = 100;

// Definições para o Buzzer
#define BUZZER_PIN 21

// Definições para Snake Game
#define SNAKE_MAX_LENGTH 100
#define SNAKE_GRID_SIZE 4
typedef struct {
    int x;
    int y;
} Point;

Point snake[SNAKE_MAX_LENGTH];
int snake_length = 3;
Point food;
int snake_direction = 0; // 0=direita, 1=baixo, 2=esquerda, 3=cima
int snake_score = 0;

// Definições para Drawing Canvas
int cursor_x = 64;
int cursor_y = 16;
bool drawing_enabled = false;

// Definições para RGB Light Show
int light_pattern = 0;  // 0-4 diferentes padrões
int light_speed = 50;   // Velocidade da animação

// Definições para Reaction Game
uint32_t reaction_times[3] = {0, 0, 0}; // Top 3 scores
int reaction_attempts = 0;

// Notas musicais para a música tema de Star Wars
const uint star_wars_notes[] = {
    330, 330, 330, 262, 392, 523, 330, 262,
    392, 523, 330, 659, 659, 659, 698, 523,
    415, 349, 330, 262, 392, 523, 330, 262,
    392, 523, 330, 659, 659, 659, 698, 523,
    415, 349, 330, 523, 494, 440, 392, 330,
    659, 784, 659, 523, 494, 440, 392, 330,
    659, 659, 330, 784, 880, 698, 784, 659,
    523, 494, 440, 392, 659, 784, 659, 523,
    494, 440, 392, 330, 659, 523, 659, 262,
    330, 294, 247, 262, 220, 262, 330, 262,
    330, 294, 247, 262, 330, 392, 523, 440,
    349, 330, 659, 784, 659, 523, 494, 440,
    392, 659, 784, 659, 523, 494, 440, 392
};

// Duração das notas em milissegundos
const uint note_duration[] = {
    500, 500, 500, 350, 150, 300, 500, 350,
    150, 300, 500, 500, 500, 500, 350, 150,
    300, 500, 500, 350, 150, 300, 500, 350,
    150, 300, 650, 500, 150, 300, 500, 350,
    150, 300, 500, 150, 300, 500, 350, 150,
    300, 650, 500, 350, 150, 300, 500, 350,
    150, 300, 500, 500, 500, 500, 350, 150,
    300, 500, 500, 350, 150, 300, 500, 350,
    150, 300, 500, 350, 150, 300, 500, 500,
    350, 150, 300, 500, 500, 350, 150, 300,
};

// Super Mario Bros Theme
const uint mario_notes[] = {
    660, 660, 0, 660, 0, 523, 660, 0, 784, 0, 0, 0, 392, 0, 0, 0,
    523, 0, 0, 392, 0, 0, 330, 0, 0, 440, 0, 494, 0, 466, 0, 440, 0,
    392, 0, 659, 0, 784, 0, 880, 0, 698, 784, 0, 659, 0, 523, 0, 587, 0, 494, 0
};

const uint mario_duration[] = {
    100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
    100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100,
    100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100
};

// Tetris Theme
const uint tetris_notes[] = {
    658, 494, 523, 587, 523, 494, 440, 440, 523, 658, 587, 523, 494, 494, 523, 587, 658, 523, 440, 440,
    0, 587, 698, 880, 784, 698, 658, 523, 658, 587, 523, 494, 494, 523, 587, 658, 523, 440, 440
};

const uint tetris_duration[] = {
    400, 200, 200, 400, 200, 200, 400, 200, 200, 400, 200, 200, 400, 200, 200, 400, 400, 400, 400, 400,
    200, 400, 200, 400, 200, 200, 400, 200, 400, 200, 200, 400, 200, 200, 400, 400, 400, 400, 400
};

int current_song = 0;  // 0=Star Wars, 1=Mario, 2=Tetris

// Funções do Menu
void init_oled();
void display_menu();
void display_message();
void init_joystick();
int read_joystick_y();
int read_joystick_x();
int read_joystick_button();
void navigate_menu();
void ssd1306_draw_filled_rectangle(uint8_t *buffer, int x, int y, int width, int height, bool color);
void ssd1306_draw_pixel(uint8_t *buffer, int x, int y, bool color);

// Funções do Joystick LED
void setup_pwm_led(uint led, uint *slice, uint16_t level);
void setup_joystick();
void joystick_read_axis(uint16_t *vrx_value, uint16_t *vry_value);
void run_joystick_led();

// Funções do LED PWM
void setup_pwm();
void run_led_pwm();

// Funções do Buzzer
void pwm_init_buzzer(uint pin);
void play_tone(uint pin, uint frequency, uint duration_ms);
void play_star_wars(uint pin);
void play_mario(uint pin);
void play_tetris(uint pin);
void stop_buzzer(uint pin);

// Funções do Snake Game
void init_snake();
void generate_food();
void update_snake();
void draw_snake(uint8_t *buffer);
bool check_collision();
void run_snake_game();

// Funções do Drawing Canvas
void run_drawing_canvas();
void draw_cursor(uint8_t *buffer, int x, int y);

// Funções do RGB Light Show
void run_rgb_light_show();
void pattern_rainbow(int step);
void pattern_breathing(int step);
void pattern_police(int step);
void pattern_disco(int step);
void pattern_sunset(int step);
void set_rgb_color(uint8_t r, uint8_t g, uint8_t b);

// Funções do Music Player
void run_music_player();
void display_music_menu();

// Funções do Reaction Game
void run_reaction_game();
void display_reaction_results(uint32_t time_ms);

void init_oled() {
    i2c_init(i2c1, ssd1306_i2c_clock * 1000);
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
    ssd1306_init();
}

void display_menu() {
    struct render_area frame_area = {
        start_column : 0,
        end_column : ssd1306_width - 1,
        start_page : 0,
        end_page : ssd1306_n_pages - 1
    };

    calculate_render_area_buffer_length(&frame_area);

    uint8_t ssd[ssd1306_buffer_length];
    memset(ssd, 0, ssd1306_buffer_length);

    // Ajustar scroll_offset com base no item selecionado
    if (selected_item < scroll_offset) {
        scroll_offset = selected_item;
    } else if (selected_item >= scroll_offset + VISIBLE_ITEMS) {
        scroll_offset = selected_item - VISIBLE_ITEMS + 1;
    }

    // Desenhar indicador de scroll superior
    if (scroll_offset > 0) {
        ssd1306_draw_string(ssd, 120, 0, "^");
    }

    // Desenhar itens visíveis
    for (int i = 0; i < VISIBLE_ITEMS && (scroll_offset + i) < MENU_ITEMS; i++) {
        int menu_index = scroll_offset + i;
        if (menu_index == selected_item) {
            ssd1306_draw_filled_rectangle(ssd, 0, i * 8, ssd1306_width, 8, true);
            ssd1306_draw_string(ssd, 5, i * 8, menu[menu_index]);
        } else {
            ssd1306_draw_string(ssd, 5, i * 8, menu[menu_index]);
        }
    }

    // Desenhar indicador de scroll inferior
    if (scroll_offset + VISIBLE_ITEMS < MENU_ITEMS) {
        ssd1306_draw_string(ssd, 120, 16, "v");
    }

    render_on_display(ssd, &frame_area);
}



void display_message() {
    struct render_area frame_area = {
        start_column : 0,
        end_column : ssd1306_width - 1,
        start_page : 0,
        end_page : ssd1306_n_pages - 1
    };

    calculate_render_area_buffer_length(&frame_area);

    uint8_t ssd[ssd1306_buffer_length];
    memset(ssd, 0, ssd1306_buffer_length);

    ssd1306_draw_string(ssd, 5, 16, messages[selected_item]); // Exibe a mensagem correspondente

    render_on_display(ssd, &frame_area);
}

void init_joystick() {
    adc_init();
    adc_gpio_init(JOYSTICK_X_PIN);
    adc_gpio_init(JOYSTICK_Y_PIN);
    gpio_init(JOYSTICK_BTN_PIN);
    gpio_set_dir(JOYSTICK_BTN_PIN, GPIO_IN);
    gpio_pull_up(JOYSTICK_BTN_PIN); // Configura resistores de pull-up internos
}

int read_joystick_y() {
    adc_select_input(0); // Corrigido para ler o eixo Y
    return adc_read();
}

int read_joystick_x() {
    adc_select_input(1); // Ler o eixo X
    return adc_read();
}


int read_joystick_button() {
    static uint32_t last_press_time = 0;
    uint32_t current_time = to_ms_since_boot(get_absolute_time());

    if (!gpio_get(JOYSTICK_BTN_PIN)) {
        if (current_time - last_press_time > 400) { // 400 ms debounce time
            last_press_time = current_time;
            return 1; // Botão pressionado
        }
    }
    return 0; // Botão não pressionado
}

void stop_buzzer(uint pin) {
    pwm_set_gpio_level(pin, 0); // Desligar o buzzer
}
void navigate_menu() {
    int y_value = read_joystick_y();
    if (y_value > 3000) { // Corrigido para mover para baixo
        selected_item = (selected_item - 1 + MENU_ITEMS) % MENU_ITEMS;
        display_menu();
        sleep_ms(200);
    } else if (y_value < 1000) { // Corrigido para mover para cima
        selected_item = (selected_item + 1) % MENU_ITEMS;
        display_menu();
        sleep_ms(200);
    }

    if (read_joystick_button()) {
        in_message_screen = 1;
        display_message();
        sleep_ms(300);

        menu_state = 1; // Reiniciar o estado do menu

        // Executar a ação correspondente à opção selecionada
        if (selected_item == 0) {
            run_joystick_led();
        } else if (selected_item == 1) {
            run_led_pwm();
        } else if (selected_item == 2) {
            play_star_wars(BUZZER_PIN);
        } else if (selected_item == 3) {
            run_snake_game();
        } else if (selected_item == 4) {
            run_drawing_canvas();
        } else if (selected_item == 5) {
            run_rgb_light_show();
        } else if (selected_item == 6) {
            run_music_player();
        } else if (selected_item == 7) {
            run_reaction_game();
        }

        // Após sair da função, retornar ao menu
        display_menu();
        in_message_screen = 0;
    }
}


void ssd1306_draw_filled_rectangle(uint8_t *buffer, int x, int y, int width, int height, bool color) {
    for (int i = x; i < x + width; i++) {
        for (int j = y; j < y + height; j++) {
            ssd1306_draw_pixel(buffer, i, j, color);
        }
    }
}

void ssd1306_draw_pixel(uint8_t *buffer, int x, int y, bool color) {
    if (x >= 0 && x < ssd1306_width && y >= 0 && y < ssd1306_height) {
        if (color) {
            buffer[x + (y / 8) * ssd1306_width] |= (1 << (y % 8));
        } else {
            buffer[x + (y / 8) * ssd1306_width] &= ~(1 << (y % 8));
        }
    }
}

void setup_pwm_led(uint led, uint *slice, uint16_t level) {
    gpio_set_function(led, GPIO_FUNC_PWM);
    *slice = pwm_gpio_to_slice_num(led);
    pwm_set_clkdiv(*slice, DIVIDER_PWM);
    pwm_set_wrap(*slice, PERIOD);
    pwm_set_gpio_level(led, level);
    pwm_set_enabled(*slice, true);
}

void setup_joystick() {
    adc_init();
    adc_gpio_init(VRX);
    adc_gpio_init(VRY);
    gpio_init(SW);
    gpio_set_dir(SW, GPIO_IN);
    gpio_pull_up(SW);
}

void joystick_read_axis(uint16_t *vrx_value, uint16_t *vry_value) {
    adc_select_input(ADC_CHANNEL_0);
    sleep_us(2);
    *vrx_value = adc_read();

    adc_select_input(ADC_CHANNEL_1);
    sleep_us(2);
    *vry_value = adc_read();
}

void run_joystick_led() {
    uint16_t vrx_value, vry_value;
    setup_joystick();
    setup_pwm_led(LED_B, &slice_led_b, led_b_level);
    setup_pwm_led(LED_R, &slice_led_r, led_r_level);
    while (menu_state) {
        joystick_read_axis(&vrx_value, &vry_value);
        pwm_set_gpio_level(LED_B, vrx_value);
        pwm_set_gpio_level(LED_R, vry_value);
        if (read_joystick_button()) {
            menu_state = 0; // Sair do loop e retornar ao menu
            pwm_set_gpio_level(LED_B, 0); // Apagar LED azul
            pwm_set_gpio_level(LED_R, 0); // Apagar LED vermelho
            break; // Sair do loop imediatamente
        }
        sleep_ms(100); // Reduzir o tempo de espera para melhorar a resposta
    }
}

void setup_pwm() {
    uint slice;
    gpio_set_function(LED, GPIO_FUNC_PWM);
    slice = pwm_gpio_to_slice_num(LED);
    pwm_set_clkdiv(slice, DIVIDER_PWM_LED);
    pwm_set_wrap(slice, PERIOD_LED);
    pwm_set_gpio_level(LED, led_level);
    pwm_set_enabled(slice, true);
}

void run_led_pwm() {
    uint up_down = 1;
    setup_pwm();
    while (menu_state) {
        pwm_set_gpio_level(LED, led_level);
        sleep_ms(100); // Reduzir o tempo de espera para melhorar a resposta
        if (up_down) {
            led_level += LED_STEP;
            if (led_level >= PERIOD_LED)
                up_down = 0;
        } else {
            led_level -= LED_STEP;
            if (led_level <= LED_STEP)
                up_down = 1;
        }
        if (read_joystick_button()) {
            menu_state = 0; // Sair do loop e retornar ao menu
            pwm_set_gpio_level(LED, 0); // Apagar LED
            break; // Sair do loop imediatamente
        }
    }
}

void pwm_init_buzzer(uint pin) {
    gpio_set_function(pin, GPIO_FUNC_PWM);
    uint slice_num = pwm_gpio_to_slice_num(pin);
    pwm_config config = pwm_get_default_config();
    pwm_config_set_clkdiv(&config, 4.0f); // Ajusta divisor de clock
    pwm_init(slice_num, &config, true);
    pwm_set_gpio_level(pin, 0); // Desliga o PWM inicialmente
}

void play_tone(uint pin, uint frequency, uint duration_ms) {
    uint slice_num = pwm_gpio_to_slice_num(pin);
    uint32_t clock_freq = clock_get_hz(clk_sys);
    uint32_t top = clock_freq / frequency - 1;

    pwm_set_wrap(slice_num, top);
    pwm_set_gpio_level(pin, top / 2); // 50% de duty cycle

    sleep_ms(duration_ms);

    pwm_set_gpio_level(pin, 0); // Desliga o som após a duração
    sleep_ms(50); // Pausa entre notas
}

void play_star_wars(uint pin) {
    for (int i = 0; i < sizeof(star_wars_notes) / sizeof(star_wars_notes[0]) && menu_state; i++) {
        if (star_wars_notes[i] == 0) {
            sleep_ms(note_duration[i]);
        } else {
            play_tone(pin, star_wars_notes[i], note_duration[i]);
        }
        if (read_joystick_button()) {
            menu_state = 0; // Sair do loop e retornar ao menu
            stop_buzzer(pin); // Desligar o buzzer
            break;
        }
    }
    stop_buzzer(pin); // Certificar que o buzzer está desligado ao sair da função
}

int main() {
    stdio_init_all();
    init_oled();
    init_joystick();
    pwm_init_buzzer(BUZZER_PIN);
    display_menu();

    while (true) {
        if (in_message_screen) {
            // checa se o usuario quer fechar a mensagem de aviso e voltar pro menu
            if (read_joystick_button()) {
                in_message_screen = 0;
                display_menu();
                sleep_ms(100); // debounce basico do botao
            }
        } else {
            // usuario esta navegando pelo menu principal
            navigate_menu();
            if (read_joystick_button()) {
                in_message_screen = 1;
                display_message();
                sleep_ms(100);

                menu_state = 1; // Reiniciar o estado do menu

                // Executar a ação correspondente à opção selecionada no OLED
                if (selected_item == 0) {
                    run_joystick_led(); // mini-game do joystick com led
                } else if (selected_item == 1) {
                    run_led_pwm();
                } else if (selected_item == 2) {
                    play_star_wars(BUZZER_PIN);
                }

                // Após sair da função, retornar ao menu
                display_menu();
                in_message_screen = 0;
                stop_buzzer(BUZZER_PIN); // Certificar que o buzzer está desligado ao sair da função
            }
        }
        sleep_ms(100);
    }
    return 0;
}
