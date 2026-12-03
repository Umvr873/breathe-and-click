# Joystick & Pressure‐Sensor Controlled Mouse
import mouse, time, serial

mouse.FAILSAFE = False
ser = serial.Serial('com5', 9600)  # adjust COM port as needed
time.sleep(1)  # let Arduino reboot

while True:
    line = ser.readline().decode('ascii', errors='ignore').strip()
    
    # 1) joystick data: "x:y:z"
    if ':' in line:
        try:
            xs, ys, zs = line.split(':')
            x, y, z = int(xs), int(ys), int(zs)
        except ValueError:
            continue  # malformed line, skip
        
        # move cursor
        X, Y = mouse.get_position()
        mouse.move(X + x, Y - y)
        
        # joystick button
        if z == 1:
            mouse.click(button='left')
    
    # 2) pressure‐sensor single click
    elif line == "Single click":
        mouse.click(button='left')
    
    # 3) pressure‐sensor double click
    elif line == "Double click":
        # either use built‐in:
        try:
            mouse.double_click(button='left')
        except AttributeError:
            # fallback to two quick clicks
            mouse.click(button='left')
            time.sleep(0.05)
            mouse.click(button='left')
