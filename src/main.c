
#define SEG_A_PIN GPIO_PIN_0
#define SEG_B_PIN GPIO_PIN_1
#define SEG_C_PIN GPIO_PIN_2
#define SEG_D_PIN GPIO_PIN_3
#define SEG_E_PIN GPIO_PIN_4
#define SEG_F_PIN GPIO_PIN_5
#define SEG_G_PIN GPIO_PIN_6
#define DIGIT_1_PIN GPIO_PIN_7
#define DIGIT_2_PIN GPIO_PIN_8
#define DIGIT_3_PIN GPIO_PIN_9
#define DIGIT_4_PIN GPIO_PIN_10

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

void displayDigit(uint8_t digit, uint8_t position) {
    HAL_GPIO_WritePin(GPIOB, DIGIT_1_PIN | DIGIT_2_PIN | DIGIT_3_PIN | DIGIT_4_PIN, GPIO_PIN_RESET);
    GPIOA->ODR &= ~0x7F;
    GPIOA->ODR |= digitPatterns[digit];
    HAL_GPIO_WritePin(GPIOB, (1 << position), GPIO_PIN_SET);
}

uint8_t cur_time[4] = {0,0,0,0};
uint8_t pos = 0;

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

void TIM2_IRQHandler(void) {
    displayDigit(cur_time[pos], pos);
    pos +=1;
    if(pos > 3){
        pos = 0;
    }
}

