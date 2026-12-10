"""
23 - Serial Communication (COA Unit 5)
========================================
What is this?  Send a byte as an asynchronous serial frame - start bit,
data bits, parity bit, stop bit - then decode it back, and compare
asynchronous with synchronous transmission.
Why it matters: AKTU Unit 5 - serial communication is the last Unit 5
topic; start/stop bits and parity are standard exam questions, and this
is how UARTs (keyboards, old modems, microcontrollers) really talk.
How it works: Asynchronous: each byte is wrapped in its own frame -
0 (start), 8 data bits (least significant first), 1 parity bit (even
parity: the total number of 1s is even), 1 (stop). The receiver checks
the start/stop bits and the parity to spot errors.
"""


def even_parity_bit(data_bits):
    """Even parity: return 1 if the data has an ODD number of 1s (so the
    total, data + parity, becomes even), else 0."""
    return 1 if sum(data_bits) % 2 == 1 else 0


def encode_byte(value):
    """Wrap one byte (0-255) in an async serial frame.

    Frame: [start 0] [8 data bits, LSB first] [parity] [stop 1].
    Returns the frame as a list of bits."""
    data_bits = [(value >> i) & 1 for i in range(8)]   # LSB first
    parity = even_parity_bit(data_bits)
    frame = [0] + data_bits + [parity, 1]
    return frame


def decode_frame(frame):
    """Decode one frame back to a byte, checking start, stop and parity.

    Returns (value, ok, message) - ok is False if any check fails."""
    if frame[0] != 0:
        return None, False, "bad start bit (expected 0)"
    if frame[-1] != 1:
        return None, False, "bad stop bit (expected 1)"
    data_bits = frame[1:9]
    parity = frame[9]
    if parity != even_parity_bit(data_bits):
        return None, False, "PARITY ERROR - a bit was flipped!"
    value = 0
    for i, bit in enumerate(data_bits):
        value |= bit << i        # first data bit is the least significant
    return value, True, "OK"


def frame_str(frame):
    """Print a frame with its parts labelled."""
    return (f"start={frame[0]} data={''.join(map(str, frame[1:9]))} "
            f"(LSB first) parity={frame[9]} stop={frame[10]}")


def show_char(ch):
    """Encode one character, print the frame, decode it back."""
    value = ord(ch)
    frame = encode_byte(value)
    print(f"  '{ch}' = {value} = {format(value, '08b')}")
    print(f"    Frame: {frame_str(frame)}")
    decoded, ok, message = decode_frame(frame)
    print(f"    Decoded: {decoded} ('{chr(decoded)}') - {message}")


def show_error():
    """Show parity catching a flipped bit: corrupt one data bit and decode."""
    frame = encode_byte(ord("A"))
    print(f"  Original frame for 'A': {frame_str(frame)}")
    corrupted = frame[:]                 # copy the frame
    corrupted[3] = 1 - corrupted[3]      # flip one data bit (an error!)
    print(f"  Corrupted frame        : {frame_str(corrupted)}")
    decoded, ok, message = decode_frame(corrupted)
    print(f"  Decoded: {decoded} - {message}")


if __name__ == "__main__":
    print("=== Asynchronous Serial Communication (COA Unit 5) ===\n")
    print("Frame: [start 0][8 data bits, LSB first][even parity][stop 1]")
    print("The receiver uses the start bit to know when a byte begins,")
    print("and parity to spot a flipped bit.\n")
    show_char("A")
    show_char("z")
    print("\nError detection - flip one bit in the frame:")
    show_error()
    print("\nSynchronous vs asynchronous:")
    print("  Asynchronous: each byte has its own start/stop bits; no shared")
    print("    clock, so it is simple but wastes ~20% of the bits on framing.")
    print("  Synchronous : no start/stop bits; sender and receiver share a")
    print("    clock and send blocks of data - faster, but needs clock sync")
    print("    and is more complex to build.")
    print("Key idea: async serial trades a little speed for simplicity -")
    print("that is why it is still used for keyboards, sensors and")
    print("microcontrollers (UART) today.")
