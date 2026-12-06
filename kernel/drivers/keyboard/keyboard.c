
#include "keyboard.h"

#define KEYBOARD_DATA_PORT   0x60
#define KEYBOARD_STATUS_PORT 0x64

#define KEYBOARD_BUFFER_SIZE 128

typedef uint8_t u8;
typedef uint16_t u16;

static char keyboard_buffer[KEYBOARD_BUFFER_SIZE];

static volatile unsigned int buffer_head = 0;
static volatile unsigned int buffer_tail = 0;

static int shift_pressed = 0;
static int caps_lock = 0;

/* ================= PORT I/O ================= */

static inline u8 inb(u16 port) {
    u8 value;

    __asm__ volatile(
        "inb %1, %0"
        : "=a"(value)
        : "Nd"(port)
    );

    return value;
}

static const char scancode_map[128] = {
    0,  27, '1', '2', '3', '4', '5', '6',
    '7', '8', '9', '0', '-', '=', '\b', '\t',

    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i',
    'o', 'p', '[', ']', '\n', 0, 'a', 's',

    'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',
    '\'', '`', 0, '\\', 'z', 'x', 'c', 'v',

    'b', 'n', 'm', ',', '.', '/', 0, '*',
    0, ' ', 0
};

static const char scancode_shift_map[128] = {
    0,  27, '!', '@', '#', '$', '%', '^',
    '&', '*', '(', ')', '_', '+', '\b', '\t',

    'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I',
    'O', 'P', '{', '}', '\n', 0, 'A', 'S',

    'D', 'F', 'G', 'H', 'J', 'K', 'L', ':',
    '"', '~', 0, '|', 'Z', 'X', 'C', 'V',

    'B', 'N', 'M', '<', '>', '?', 0, '*',
    0, ' ', 0
};


static void keyboard_buffer_push(char c) {
    unsigned int next =
        (buffer_head + 1) % KEYBOARD_BUFFER_SIZE;

    if (next == buffer_tail)
        return;

    keyboard_buffer[buffer_head] = c;
    buffer_head = next;
}

void keyboard_init(void) {
    buffer_head = 0;
    buffer_tail = 0;

    shift_pressed = 0;
    caps_lock = 0;
}

void keyboard_interrupt_handler(void) {
    u8 status = inb(KEYBOARD_STATUS_PORT);

    if (!(status & 0x01))
        return;

    u8 scancode = inb(KEYBOARD_DATA_PORT);

    // Left or right Shift pressed
    if (scancode == 0x2A || scancode == 0x36) {
        shift_pressed = 1;
        return;
    }

    // Left or right Shift released 
    if (scancode == 0xAA || scancode == 0xB6) {
        shift_pressed = 0;
        return;
    }

    // Caps Lock pressed
    if (scancode == 0x3A) {
        caps_lock = !caps_lock;
        return;
    }

    // Ignore key-release events
    if (scancode & 0x80)
        return;

    if (scancode >= 128)
        return;

    char c = shift_pressed
        ? scancode_shift_map[scancode]
        : scancode_map[scancode];

    // Apply Caps Lock to alphabetic characters 
    if (caps_lock && c >= 'a' && c <= 'z')
        c -= ('a' - 'A');
    else if (caps_lock && c >= 'A' && c <= 'Z')
        c += ('a' - 'A');

    if (c != 0)
        keyboard_buffer_push(c);
}



char keyboard_read_char(void) {
    while (buffer_head == buffer_tail) {
        __asm__ volatile("pause");
    }

    char c = keyboard_buffer[buffer_tail];

    buffer_tail =
        (buffer_tail + 1) % KEYBOARD_BUFFER_SIZE;

    return c;
}
