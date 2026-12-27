
5time blink coding


#include <stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830)

#define GPIOA_MODER (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR   (*(volatile uint32_t *)0x40020014)

#define GPIOC_MODER (*(volatile uint32_t *)0x40020800)
#define GPIOC_IDR   (*(volatile uint32_t *)0x40020810)
#define SYST_CSR (*(volatile uint32_t *)0xE000E010)
#define SYST_RVR (*(volatile uint32_t *)0xE000E014)
#define SYST_CVR (*(volatile uint32_t *)0xE000E018)

// 시간 지연 함수
void delay_ms(uint32_t ms)
{
    SYST_RVR = 16000 - 1;
    SYST_CVR = 0;
    SYST_CSR = 5;

    for (uint32_t i = 0; i < ms; i++)
    {
        while ((SYST_CSR & (1U << 16)) == 0)
        {
        }
    }

    SYST_CSR = 0;
}

int main(void)
{
    // 1. GPIOA, GPIOC 클럭 활성화
    RCC_AHB1ENR |= (1U << 0) | (1U << 2);
    (void)RCC_AHB1ENR;

    // 2. PA5 출력 모드 설정
    GPIOA_MODER &= ~(3U << 10);
    GPIOA_MODER |= (1U << 10);

    // 3. PC13 입력 모드 설정
    GPIOC_MODER &= ~(3U << 26);

    // 4. LED 초기 상태 OFF
    GPIOA_ODR &= ~(1U << 5);

    // 5. 무한 반복
    while (1)
    {
        // 버튼을 눌렀을 때
        if ((GPIOC_IDR & (1U << 13)) == 0)
        {
            delay_ms(30);

            // 버튼 입력 재확인
            if ((GPIOC_IDR & (1U << 13)) == 0)
            {
                // LED 5회 점멸
                for (int i = 0; i < 5; i++)
                {
                    GPIOA_ODR |= (1U << 5);
                    delay_ms(500);

                    GPIOA_ODR &= ~(1U << 5);
                    delay_ms(500);
                }

                // 버튼을 놓을 때까지 대기
                while ((GPIOC_IDR & (1U << 13)) == 0)
                {
                }

                delay_ms(30);
            }
        }
    }
}