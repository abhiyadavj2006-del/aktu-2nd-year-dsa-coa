/* ============================================================================
 * 23_serial_communication.c  |  AKTU COA (KCS-302/BCS-302) - Unit 5
 * WHAT:  Encodes a byte into an asynchronous serial frame (start bit,
 *        8 data bits, even parity bit, stop bit), then decodes it back
 *        and checks the parity - and shows a corrupted frame being caught.
 * WHY IT MATTERS: Serial communication is how keyboards, UARTs and many
 *        devices talk to a computer. Exams ask you to draw the frame for
 *        a character and to find the parity bit. This builds the frame.
 * HOW IT WORKS: A frame is 11 bits: 0 (start), 8 data bits (LSB first),
 *        1 parity bit (even parity: the total number of 1s in data +
 *        parity must be even), 1 (stop). Decoding reads the bits back,
 *        checks the start/stop bits and re-counts the 1s for parity.
 * ========================================================================== */
#include <stdio.h>

/* Count the number of 1 bits in a byte (used for parity). */
int count_ones(unsigned char b) {
    int count = 0, i;
    for (i = 0; i < 8; i++) if ((b >> i) & 1) count++;
    return count;
}

/* Build the 11-bit frame for a byte. frame[0] = start, [1..8] = data, [9] = parity, [10] = stop. */
void encode_frame(unsigned char ch, int frame[11]) {
    int i;
    frame[0] = 0;                       /* start bit: always 0 */
    for (i = 0; i < 8; i++)
        frame[1 + i] = (ch >> i) & 1;   /* data bits, least-significant first */
    /* Even parity: parity bit makes the total number of 1s even. */
    frame[9] = (count_ones(ch) % 2 == 0) ? 0 : 1;
    frame[10] = 1;                      /* stop bit: always 1 */
}

/* Decode a frame. Returns the byte, or -1 if the frame is broken. */
int decode_frame(const int frame[11]) {
    int i;
    unsigned char ch = 0;
    if (frame[0] != 0)  { printf("  ERROR: start bit is not 0!\n"); return -1; }
    if (frame[10] != 1) { printf("  ERROR: stop bit is not 1!\n");  return -1; }
    for (i = 0; i < 8; i++)
        if (frame[1 + i]) ch |= (unsigned char)(1 << i);
    /* Check the parity: data 1s + parity bit must be even. */
    if ((count_ones(ch) + frame[9]) % 2 != 0) {
        printf("  ERROR: parity check failed - a bit was corrupted!\n");
        return -1;
    }
    return ch;
}

void print_frame(const int frame[11]) {
    int i;
    printf("  Frame: ");
    for (i = 0; i < 11; i++) printf("%d", frame[i]);
    printf("   (start | data LSB-first | parity | stop)\n");
}

int main(void) {
    unsigned char ch = 'A';   /* 65 = 01000001 */
    int frame[11];
    int decoded;

    printf("=== Asynchronous Serial Communication (Unit 5) ===\n\n");
    printf("Character '%c' = %d = binary ", ch, ch);
    int i;
    for (i = 7; i >= 0; i--) putchar(((ch >> i) & 1) ? '1' : '0');
    printf("  (data 1s = %d, so even-parity bit = %d)\n\n", count_ones(ch), count_ones(ch) % 2);

    encode_frame(ch, frame);
    print_frame(frame);
    decoded = decode_frame(frame);
    if (decoded != -1)
        printf("  Decoded back to '%c' (%d) - parity OK, frame good.\n\n", decoded, decoded);

    /* Now corrupt one data bit and show the parity check catching it. */
    printf("Corrupting one data bit (flipping frame bit 3) and decoding again:\n");
    frame[3] = frame[3] ? 0 : 1;
    print_frame(frame);
    decoded = decode_frame(frame);
    if (decoded == -1)
        printf("  Frame rejected - the parity bit caught the error.\n\n");

    printf("--- Synchronous vs asynchronous ---\n");
    printf("Asynchronous (shown above): no shared clock. Each frame carries\n");
    printf("  its own start/stop bits, so the receiver can sync per byte.\n");
    printf("  Cost: 11 bits sent for 8 bits of data (about 27%% overhead).\n");
    printf("Synchronous: sender and receiver share a clock, so no start/\n");
    printf("  stop bits are needed - faster, but both ends must stay in sync\n");
    printf("  and a whole block is sent at once (e.g. with sync characters).\n");
    return 0;
}
