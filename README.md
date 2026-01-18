# Arduino ATM Machine Simulation

This project is a simplified **ATM machine simulation built using Arduino**, designed to demonstrate user authentication, menu navigation, and basic banking operations using embedded systems.

The system uses a **4×4 keypad**, **16×2 I2C LCD**, **push buttons**, and a **buzzer** to simulate core ATM functionalities such as PIN verification, balance inquiry, deposits, and withdrawals.

---

## Hardware Components

- Arduino board (Uno / Nano / compatible)
- 4×4 Matrix Keypad
- 16×2 LCD with I2C module (address: `0x27`)
- 2 Push buttons (navigation)
- Buzzer
- Jumper wires & breadboard

---

## Libraries Used

- `Keypad.h`
- `LiquidCrystal_I2C.h`

---

## System Overview

### Account System
- The ATM stores **multiple accounts** using a struct:
  - PIN (String)
  - Balance (integer)
- PINs are predefined in the code (for simulation purposes).
- Each session operates on a selected account.

### User Flow
1. **Start Screen**
   - Displays welcome message
   - Waits for any button press

2. **PIN Entry**
   - User enters a 4-character PIN via keypad
   - Each keypress triggers a buzzer sound

3. **PIN Validation**
   - If invalid → error message
   - If valid → access granted

4. **Balance Display**
   - Shows current account balance
   - User can return or proceed to actions

5. **Transaction Selection**
   - Choose between:
     - Pay (withdraw)
     - Earn (deposit)

6. **Amount Entry**
   - Numbers entered via keypad
   - `#` to confirm
   - `*` to cancel

7. **Transaction Execution**
   - Balance updated accordingly
   - New balance displayed

---

## 🎛 Controls

### Keypad
- Numbers: amount input
- `#` → confirm
- `*` → cancel

### Push Buttons
- Left button → go back / pay
- Right button → proceed / earn

---

## Feedback System

- Buzzer provides audio feedback for:
  - Button presses
  - Successful actions
  - Menu confirmations

---

## Limitations

- PINs and balances are hardcoded
- No data persistence after power-off
- No overdraft protection
- Educational simulation only (not secure)

---

## Possible Improvements

- EEPROM storage for persistent accounts
- Password masking on LCD
- Error handling for insufficient balance
- Admin mode for account management
- Real-time clock integration

---

## Demo Video
[https://youtu.be/e1mrNRoLkyo]

## Author

**Manuel Kamouh**  
Arduino & Robotics Projects  
