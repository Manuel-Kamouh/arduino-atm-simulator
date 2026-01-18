#include <Keypad.h>
#include <LiquidCrystal_I2C.h>

int pb_left = 10;
int pb_right = 11;
int left_state;
int right_state;

int buzzer = 12;

const byte rows=4;
const byte cols=4;

char keys[rows][cols] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowpins[rows] = {9,8,7,6};
byte colpins[cols] = {5,4,3,2};

Keypad keypad = Keypad(makeKeymap(keys), rowpins, colpins, rows, cols);

LiquidCrystal_I2C lcd(0x27, 16, 2);

struct Account {
  String pin;
  int balance;
};

//String valid_pins[4] = {"A123", "B321", "C012", "D345"};

Account accounts[4] = {{"A123",5}, {"B321",5}, {"C012",5}, {"D345",5}};

void setup() {
  pinMode(pb_left, INPUT_PULLUP);
  pinMode(pb_right, INPUT_PULLUP);
  Serial.begin(9600);
  lcd.init();
  lcd.begin(16, 2);
  lcd.backlight();
  lcd.clear();

}

void loop() {
  start();
  String pin = enter_pin();
  Serial.println(pin);
  int index = if_valid(pin);
  if (index==-1){
    not_valid();
  }
  else {
    int mode = view_balance(accounts[index]);
    Serial.println(mode);
    if (mode==0) {return;}
    int mode2 = pay_earn();
    int amount = enter_amount();
    if (amount==0) {no_action();}
    if (mode2 == 0) {pay(accounts[index], amount);}
    else {earn(accounts[index], amount);}
  }

}

String enter_pin(){
  String pin = "";
  char key = keypad.getKey();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Enter Pin:");
  lcd.setCursor(0,1);
  lcd.cursor_on();

  for (int i=0; i<=3; i++){
    key = keypad.getKey();
    while (key == NO_KEY){key = keypad.getKey();}
    lcd.print(key);
    tone(buzzer, 1000);
    delay(50);
    noTone(buzzer);
    pin  = pin + key;
  }
  

  return pin;
}


void start(){
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Manuel's bank");
  lcd.setCursor(0, 1);
  lcd.print("press any button");
  left_state = digitalRead(pb_left);
  right_state = digitalRead(pb_right);
  while (left_state != 0 && right_state !=0) {
    left_state = digitalRead(pb_left);
    right_state = digitalRead(pb_right);
  }

  tone(buzzer, 1000);
  delay(250);
  noTone(buzzer);

}

int if_valid(String pin){
  for (int i = 0; i<=3; i++){
    if (pin == accounts[i].pin){return i;}
  }
  return -1;

}

void not_valid(){
  lcd.clear();
  lcd.cursor_off();
  lcd.setCursor(0, 0);
  lcd.print("Invalid Pin");
  delay(1000);
}

int view_balance(Account account){
  lcd.clear();
  lcd.noCursor();
  lcd.setCursor(0, 0);
  lcd.print("Balance:");
  lcd.print(account.balance);
  lcd.setCursor(0, 1);
  lcd.print("<-back  action->");
  left_state = digitalRead(pb_left);
  right_state = digitalRead(pb_right);
  while (left_state!=0 && right_state!=0){
    left_state = digitalRead(pb_left);
    right_state = digitalRead(pb_right);
  }
  left_state = digitalRead(pb_left);
  right_state = digitalRead(pb_right);

  int return_val;
  if (left_state == 0){return_val = 0;}
  else{return_val=1;}

  while (left_state!=1 || right_state!=1){
    left_state = digitalRead(pb_left);
    right_state = digitalRead(pb_right);
  }

  tone(buzzer, 1500);
  delay(250);
  noTone(buzzer);
  
  return return_val;
}

int pay_earn(){
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.print("<-pay  earn->");

  left_state = digitalRead(pb_left);
  right_state = digitalRead(pb_right);
  while (left_state != 0 && right_state !=0) {
    left_state = digitalRead(pb_left);
    right_state = digitalRead(pb_right);
  }
  int return_val;
  if (left_state==0) {return_val=0;}
  else {return_val=1;}

  tone(buzzer, 1000);
  delay(250);
  noTone(buzzer);

  return return_val;
  
}

int enter_amount() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter the amount:");
  lcd.setCursor(0, 1);
  lcd.cursor_on();

  String text = "";
  char num;
  int amount = 0;

  while (true) {
    num = keypad.getKey();          // read key **once**
    if (num == NO_KEY) {continue;}    // no key pressed, skip

    if (num == '*') {               // cancel
      amount = 0;
      break;
    }

    if (num == '#') {               // confirm
      amount = text.toInt();
      break;
    }

    // If it's a number key
    lcd.print(num);
    tone(buzzer, 1000);
    delay(50);
    noTone(buzzer);
    text += num;
  }

  tone(buzzer, 900);
  delay(250);
  noTone(buzzer);
  lcd.cursor_off();
  Serial.println(amount);
  return amount;
}


void earn(Account &account, int amount){
  account.balance = account.balance + amount;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("new balance:");
  lcd.print(account.balance);
  delay(5000);
}

void pay(Account &account, int amount){
  account.balance = account.balance - amount;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("new balance:");
  lcd.print(account.balance);
  delay(5000);
}

void no_action(){
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("No Action");
  delay(5000);
}