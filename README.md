# Описание проекта

<div style="display: flex; align-items: center;">
    <img src="PCB/led.png" alt="описание" style="margin-right: 10px;"width="200">
    <p>Этот проект представляет собой цифровые часы на базе микроконтроллера STM32G030C6T6, использующего светодиодныe модули Edison LED. Часы показывают текущее время и могут быть легко настроены благодаря двум тактовым кнопкам на плате.</p>
</div>

<div style="text-align: center;">
<img src="PCB/PCB.svg" alt="Мое изображение" width="600" />
</div>






# Компоненты
| Наименование | Цена | Кол-во | Сумма |
|--|--|--|--|
| STM32G030C6T6 | 3.50 | 1 | 3.50 |
| Edison LED | 0.30 | 28 | 8.40 |
| TYPE C USB 18 | 0.31 | 1 | 0.31 |
| 1117-3V3 | 0.23 | 1 | 0.23 |
| BC807-25 | 0.10 | 7 | 0.70 |
| BDP949 | 2.80 | 4 | 11.20 |
| 1k 1206 | 0.04 | 11 | 0.44 |
| 32.768кГц 3x8мм | 0.56 | 1 | 0.56 |
| 5пФ 0805 | 0.07 | 1 | 0.07 |
| 100nF 0603 | 0.07 | 3 | 0.21 |
| KLS7-TS4407-1.5-180 | 0.44 | 2 | 0.88 |
| Cтеклотекстолит 150х250мм (1.5мм, 18мкм) | 20.50 | 1 | 20.50 |
| Итого |  | 33 | 47.00 |



# Код 

Я спецйально подключил все сегменты к порту GPIOA,
```
#define SEG_A_PIN GPIO_PIN_0
#define SEG_B_PIN GPIO_PIN_1
#define SEG_C_PIN GPIO_PIN_2
#define SEG_D_PIN GPIO_PIN_3
#define SEG_E_PIN GPIO_PIN_4
#define SEG_F_PIN GPIO_PIN_5
#define SEG_G_PIN GPIO_PIN_6
```
 что бы упростить изменение состояния пинов и в дальнейшем сегментов 

```
GPIOA->ODR = 0b01001111; // 3
```

Каждая цифра имеет свою маску 
```
const uint8_t digitPatterns[10] = {
    0b00111111, // 0
    0b00000110, // 1
    0b01011011, // 2
    0b01001111, // 3
    0b01100110, // 4
    0b01101101, // 5
    0b01111101, // 6
    0b00000111, // 7
    0b01111111, // 8
    0b01101111  // 9
};
```
Функция отрисовки определенной цифры на определенной позиции
```

void displayDigit(uint8_t digit, uint8_t position) {
    HAL_GPIO_WritePin(GPIOB, DIGIT_1_PIN | DIGIT_2_PIN | DIGIT_3_PIN | DIGIT_4_PIN, GPIO_PIN_RESET);
    GPIOA->ODR &= ~0x7F;
    GPIOA->ODR |= digitPatterns[digit];
    HAL_GPIO_WritePin(GPIOB, (1 << position), GPIO_PIN_SET);
}
```

Будем хранить время и отображаемую позицию 
```
uint8_t cur_time[4] = {0,0,0,0};
uint8_t pos = 0;
```

Каждую секунду по прерыванию RTC будем обновлять текущее время 
```
void RTC_AlarmA_Name_IRQHandler(void) {
    HAL_RTC_AlarmAIRQHandler(&hrtc);

    
    cur_time[3] +=1;
    if(cur_time[3] > 9)
    {
        cur_time[3] = 0;
        cur_time[2] +=1;
        if(cur_time[2] > 5)
        {
            cur_time[2] = 0;
            cur_time[1] += 1;
            if(cur_time[1] > 9)
            {
                cur_time[0] += 1;
                cur_time[1] = 0;
            }
            if(cur_time[0] > 1 && cur_time[1] > 3)
            {
                cur_time[0] = 0;
                cur_time[1] = 0;
                cur_time[2] = 0;
                cur_time[3] = 0;
            }
        }
    }
}
```

А по прерыванию таймера TIM2 будем менять отображаемую цифру 
```
void TIM2_IRQHandler(void) {
    displayDigit(cur_time[pos], pos);
    pos +=1;
    if(pos > 3){
        pos = 0;
    }
}
```

