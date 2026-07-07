def generate_serial(login):
    # Ensure the login meets the minimum length requirement
    if len(login) < 6:
        print("Error: Login must be at least 6 characters long.")
        return None

    # Step A: Initialization (using the 4th character, index 3)
    # 0xffffffff mask ensures we simulate 32-bit unsigned integer behavior
    expected_serial = ((ord(login[3]) ^ 0x1337) + 0x5eeded) & 0xffffffff

    # Step B: Accumulation Loop
    for char in login:
        # Check for control characters
        if ord(char) < 32:
            print("Error: Invalid character '{}' detected.".format(char))
            return None
            
        # Perform the mixing operation
        xor_val = ord(char) ^ expected_serial
        
        # Simulate C's modulo behavior on unsigned integers
        mod_val = xor_val % 0x539
        
        # Update and mask to 32-bit unsigned int
        expected_serial = (expected_serial + mod_val) & 0xffffffff

    return expected_serial

# Example Usage:
username = "abcdef"
serial = generate_serial(username)
if serial is not None:
    print("Login:  {}".format(username))
    print("Serial: {}".format(serial))