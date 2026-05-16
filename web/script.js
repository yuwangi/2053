document.addEventListener('DOMContentLoaded', function() {
    const form = document.getElementById('configForm');
    const resultArea = document.getElementById('resultArea');
    const codeOutput = document.getElementById('codeOutput');
    const toast = document.getElementById('toast');
    const copyBtns = document.querySelectorAll('.copy-btn');

    form.addEventListener('submit', function(e) {
        e.preventDefault();

        // Basic Validation check
        if (!form.checkValidity()) {
            return;
        }

        const ledCount = document.getElementById('ledCount').value;
        const timer = document.getElementById('timer').value;
        const channel = document.getElementById('channel').value;
        const pin = document.getElementById('pin').value;

        // Custom Validation Logic (Example)
        if (parseInt(ledCount) > 1024) {
            showToast('LED 数量过多，可能导致内存不足！');
            return;
        }

        const generatedCode = generateCode(ledCount, timer, channel, pin);
        console.log(`Code generated for ${ledCount} LEDs, Pin: ${pin}`);
        codeOutput.textContent = generatedCode;
        
        resultArea.classList.remove('hidden');
        showToast('配置生成成功！');
    });

    copyBtns.forEach(btn => {
        btn.addEventListener('click', function() {
            const targetId = this.getAttribute('data-target');
            const target = document.getElementById(targetId);
            
            navigator.clipboard.writeText(target.textContent).then(() => {
                const originalText = this.textContent;
                this.textContent = '已复制';
                setTimeout(() => {
                    this.textContent = originalText;
                }, 2000);
            });
        });
    });

    function showToast(message) {
        toast.textContent = message;
        toast.classList.add('show');
        setTimeout(() => {
            toast.classList.remove('show');
        }, 3000);
    }

    function generateCode(ledCount, timer, channel, pin) {
        return `/* WS2812 Config Generated on ${new Date().toLocaleString()} */

#ifndef __WS2812_H
#define __WS2812_H

#include "main.h"

// Hardware Configuration
#define WS2812_TIMER    &h${timer.toLowerCase()}  // Using ${timer}
#define WS2812_CHANNEL  ${channel}       // Pin: ${pin}

// LED Configuration
#define WS2812_LED_NUM  ${ledCount}

// Structure for RGB Color
typedef struct {
    uint8_t R;
    uint8_t G;
    uint8_t B;
} WS2812_Color_t;

// Function Prototypes
void WS2812_Init(void);
void WS2812_SetColor(uint16_t index, uint8_t r, uint8_t g, uint8_t b);
void WS2812_Show(void);
void WS2812_SetBrightness(uint8_t brightness);

#endif`;
    }
});
