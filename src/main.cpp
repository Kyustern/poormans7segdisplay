#include "SevSeg.h"
#include "Wire.h"

#define SLAVE_ADDR 9

SevSeg sevseg; //Instantiate a seven segment controller object

// void setup(){
//     //9 = A
//     //7 = B 
//     //5 = C
//     //3 = D
//     //2 = E
//     //8 = F
//     //6 = G
//     //4 = DP
//     int testPin = 2;
//     pinMode(A4, OUTPUT);
//     pinMode(testPin, OUTPUT);
//     digitalWrite(A4,LOW);
//     digitalWrite(testPin, HIGH);
// }

// void loop(){
//   delay(1000);
// } 


    //9 = A 
    //7 = B 
    //5 = C
    //3 = D
    //2 = E
    //8 = F
    //6 = G
    //4 = DP

//Receives the long variable corresponding to the time
long time_buffer = 0;
//Receives the state of the decimal points to display
byte decimals = 0b10101010;
//Receives the current state of all digits
uint8_t segments[8];

bool display_ready = true;

enum Commands { Send_Time, Send_Date, Send_SunRiseSet };

void logtime () {
  String out = "millis : " + millis();
  Serial.println(out);
}

// Not sure the received_bytes param is actually
void i2c_receive(int received_bytes) {
  // logtime();
  Serial.println("Receiving from i2c bus...");
  //Counts the byte number to identify decimal points and time

  int sender_address;

  int byte_counter = 0;
  while(Wire.available()){
    if (byte_counter == 0) sender_address = Wire.read();
    if (byte_counter == 1) {
    
    }
    
    if (byte_counter <= 3) {
      time_buffer = (time_buffer << 8) | Wire.read();  // Shift buffer 8 bits and OR with the new byte
    } else if (byte_counter == 4) {
      decimals = (byte)(Wire.read());
    }
    byte_counter += 1;
  }

  sevseg.setNumber(time_buffer, 0);
  
  sevseg.getSegments(segments);

  //Sets the decimals points according to the byte received in the incoming i2c transfer

  byte add_dp = 0b10000000;
  byte rem_dp = 0b00000000;
      
  for (size_t digit = 0; digit < sevseg.getNumDigits(); digit++) {
    //Now check whether this digit index has to display a DP
    uint8_t current_segment = segments[digit];
    // for (int i = 0; i < 8; ++i) {
      
      // bool hasDP = ((1 << i) & decimals) != 0;
      // bool hasDP = (digit % 2) > 0;
      bool hasDP = ((1 << digit) & decimals) != 0;
      // Serial.print("hasDP : "); Serial.println(hasDP);
      if (hasDP) {
        sevseg.setSegmentsDigit(digit, (byte)(current_segment | add_dp));
      } else {
        sevseg.setSegmentsDigit(digit, (byte)(current_segment | rem_dp));
      }
    // }
  }
  
}

void i2c_request() {
  Wire.write(display_ready);
}

void setup() {  
  Serial.println("#### SETUP ####");
  //I2C Setup
  Wire.begin(SLAVE_ADDR);
  Serial.begin(9600);           // start serial for output

  //register slave address

  //onReceive : parse string data to a signed integer and display it to the user
  //onRequest : send back to controller node a status (ready or not) in JSON form

  Wire.onReceive(i2c_receive);
  Wire.onRequest(i2c_request);

  //SevSeg Setup
  byte numDigits = 8;
  // byte digitPins[] = {A0, A1, A2, A3};
  byte digitPins[] = {A0, 12, 11, 10, 13, A3, A2, A1};
  byte segmentPins[] = {9, 7, 5, 3, 2, 8, 6, 4};
  bool resistorsOnSegments = true; // 'false' means resistors are on digit pins
  // byte hardwareConfig = COMMON_ANODE; // See README.md for options
  byte hardwareConfig = COMMON_CATHODE; // See README.md for options
  bool updateWithDelays = false; // Default 'false' is Recommended
  bool leadingZeros = true; // Use 'true' if you'd like to keep the leading zeros
  bool disableDecPoint = false; // Use 'true' if your decimal point doesn't exist or isn't connected
  
  sevseg.begin(hardwareConfig, numDigits, digitPins, segmentPins, resistorsOnSegments,
  updateWithDelays, leadingZeros, disableDecPoint);
  sevseg.setBrightness(90);
  
  Serial.println("#### SETUP OK ####");
}


void loop() {
  // static unsigned long timer = millis();
  // static int deciSeconds = 0;  
  // if (millis() - timer >= 100) {
  //   timer += 100;
  //   deciSeconds++; // 100 milliSeconds is equal to 1 deciSecond
    
  //   if (deciSeconds == 10000000) { // Reset to 0 after counting for 1000 seconds.
  //     deciSeconds=0;
  //   }
  //   sevseg.setNumber(testValue, 0);
  // }
  // // sevseg.setNumber(testValue, 2);

  
  //Now segments has the current state of the digits. we add the decimal points to the desired digits
  // sevseg.getSegments(segments);
  // for (size_t digit = 0; digit < sevseg.getNumDigits(); digit++) {
  //   /* code */
  //   byte add_dp = 0x00000001;
  //   byte rem_dp = 0x00000000;
    
  //   //Now check whether this digit index has to display a DP
  //   uint8_t current_segment = segments[digit];
  //   for (int i = 0; i < 8; ++i) {
  //     bool hasDP = (decimals & (1 << i)) != 0; // Check if the i-th bit is 1
  //     if (hasDP) {
  //       sevseg.setSegmentsDigit(digit, (byte)(current_segment | add_dp));
  //     } else {
  //       sevseg.setSegmentsDigit(digit, (byte)(current_segment | rem_dp));
  //     }
      
  //   }
  // }
   
  sevseg.refreshDisplay(); // Must run repeatedly
  // delay(10);
}

/// END ///