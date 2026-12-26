// Minimal platform layer for embedding AMY in a host (no built-in audio/MIDI).
#include "amy.h"
#include <stdint.h>

void amy_platform_init(void) {}
void amy_platform_deinit(void) {}
void amy_update_tasks(void) {}

int16_t *amy_render_audio(void) {
    return NULL;
}

size_t amy_i2s_write(const uint8_t *buffer, size_t nbytes) {
    (void)buffer;
    (void)nbytes;
    return 0;
}

void delay_ms(uint32_t ms) {
    (void)ms;
}
