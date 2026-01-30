#include <M5StickCPlus2.h>

// Magic 8 Ball responses
const char* responses[] = {
    // Positive
    "It is certain",
    "It is decidedly so",
    "Without a doubt",
    "Yes, definitely",
    "You may rely on it",
    "As I see it, yes",
    "Most likely",
    "Outlook good",
    "Yes",
    "Signs point to yes",
    // Neutral
    "Reply hazy, try again",
    "Ask again later",
    "Better not tell you now",
    "Cannot predict now",
    "Concentrate and ask again",
    // Negative
    "Don't count on it",
    "My reply is no",
    "My sources say no",
    "Outlook not so good",
    "Very doubtful"
};

const int numResponses = 20;

// States
enum State {
    SHOWING_8,
    SHAKING,
    SHOWING_ANSWER,
    SHOWING_BATTERY
};

State currentState = SHOWING_8;
State previousState = SHOWING_8;

// Shake detection
float shakeThreshold = 1.8;
unsigned long lastShakeTime = 0;
unsigned long shakeStopDelay = 600;
bool wasShaking = false;

void setup() {
    auto cfg = M5.config();
    StickCP2.begin(cfg);
    
    StickCP2.Display.setRotation(1);
    StickCP2.Imu.begin();
    
    // Seed random with IMU noise
    float ax, ay, az;
    StickCP2.Imu.getAccel(&ax, &ay, &az);
    randomSeed((int)(ax * 1000) + (int)(ay * 1000) + millis());
    
    showEight();
}

void loop() {
    StickCP2.update();
    
    // Top button (BtnB) - hold for battery
    if (StickCP2.BtnB.isPressed()) {
        if (currentState != SHOWING_BATTERY) {
            previousState = currentState;
            currentState = SHOWING_BATTERY;
            showBattery();
        } else {
            // Update battery display while holding
            showBattery();
        }
        delay(100);
        return;
    }
    
    // Released top button - restore previous screen
    if (StickCP2.BtnB.wasReleased() && currentState == SHOWING_BATTERY) {
        currentState = previousState;
        restoreScreen();
        return;
    }
    
    // M5 button resets to 8
    if (StickCP2.BtnA.wasPressed()) {
        currentState = SHOWING_8;
        previousState = SHOWING_8;
        showEight();
        return;
    }
    
    // Read accelerometer
    float ax, ay, az;
    StickCP2.Imu.getAccel(&ax, &ay, &az);
    float totalAccel = sqrt(ax*ax + ay*ay + az*az);
    bool isShaking = totalAccel > shakeThreshold;
    
    switch (currentState) {
        case SHOWING_8:
        case SHOWING_ANSWER:
            if (isShaking) {
                currentState = SHAKING;
                previousState = SHAKING;
                lastShakeTime = millis();
                wasShaking = true;
            }
            break;
            
        case SHAKING:
            if (isShaking) {
                lastShakeTime = millis();
                showShakingFeedback();
            } else if (millis() - lastShakeTime > shakeStopDelay && wasShaking) {
                wasShaking = false;
                playRevealAnimation();
                showAnswer();
                currentState = SHOWING_ANSWER;
                previousState = SHOWING_ANSWER;
            }
            break;
            
        case SHOWING_BATTERY:
            // Handled above
            break;
    }
    
    delay(30);
}

void showBattery() {
    int batteryLevel = StickCP2.Power.getBatteryLevel();
    float batteryVoltage = StickCP2.Power.getBatteryVoltage() / 1000.0;
    bool isCharging = StickCP2.Power.isCharging();
    
    StickCP2.Display.fillScreen(BLACK);
    
    // Battery icon
    int battX = 85;
    int battY = 25;
    int battW = 70;
    int battH = 35;
    
    // Battery outline
    StickCP2.Display.drawRect(battX, battY, battW, battH, WHITE);
    StickCP2.Display.fillRect(battX + battW, battY + 10, 6, 15, WHITE);
    
    // Battery fill
    uint16_t fillColor;
    if (batteryLevel > 50) fillColor = TFT_GREEN;
    else if (batteryLevel > 20) fillColor = TFT_YELLOW;
    else fillColor = TFT_RED;
    
    int fillWidth = map(batteryLevel, 0, 100, 0, battW - 4);
    StickCP2.Display.fillRect(battX + 2, battY + 2, fillWidth, battH - 4, fillColor);
    
    // Percentage
    StickCP2.Display.setTextColor(WHITE);
    StickCP2.Display.setTextSize(3);
    StickCP2.Display.setCursor(85, 75);
    StickCP2.Display.printf("%d%%", batteryLevel);
    
    // Voltage
    StickCP2.Display.setTextSize(1);
    StickCP2.Display.setCursor(90, 105);
    StickCP2.Display.printf("%.2fV", batteryVoltage);
    
    // Charging status
    if (isCharging) {
        StickCP2.Display.setTextColor(TFT_GREEN);
        StickCP2.Display.setCursor(80, 120);
        StickCP2.Display.print("Charging...");
    }
}

void restoreScreen() {
    switch (previousState) {
        case SHOWING_8:
            showEight();
            break;
        case SHOWING_ANSWER:
            // Just redraw the 8 since we don't store the answer
            showEight();
            break;
        default:
            showEight();
            break;
    }
}

void showEight() {
    StickCP2.Display.fillScreen(BLACK);
    
    // Draw circle behind the 8
    StickCP2.Display.fillCircle(120, 67, 55, TFT_NAVY);
    StickCP2.Display.drawCircle(120, 67, 55, WHITE);
    
    // Draw the 8
    StickCP2.Display.setTextColor(WHITE);
    StickCP2.Display.setTextSize(7);
    StickCP2.Display.setCursor(100, 30);
    StickCP2.Display.print("8");
    
    // Instructions
    StickCP2.Display.setTextSize(1);
    StickCP2.Display.setCursor(70, 125);
    StickCP2.Display.print("Shake to reveal");
}

void showShakingFeedback() {
    // Randomize background for shaking effect
    uint16_t colors[] = {TFT_PURPLE, TFT_BLUE, TFT_NAVY, TFT_MAGENTA};
    StickCP2.Display.fillScreen(colors[random(4)]);
    
    StickCP2.Display.setTextColor(WHITE);
    StickCP2.Display.setTextSize(2);
    
    // Wobble the text position
    int offsetX = random(-5, 6);
    int offsetY = random(-5, 6);
    StickCP2.Display.setCursor(50 + offsetX, 55 + offsetY);
    StickCP2.Display.print("Thinking...");
}

void playRevealAnimation() {
    // Triangle reveal animation (like real 8 ball)
    for (int i = 0; i < 8; i++) {
        StickCP2.Display.fillScreen(TFT_NAVY);
        
        // Growing triangle
        int size = i * 8;
        StickCP2.Display.fillTriangle(
            120, 40 - size/2,           // Top
            120 - size, 90 + size/2,    // Bottom left
            120 + size, 90 + size/2,    // Bottom right
            TFT_BLUE
        );
        
        delay(60);
    }
    
    // Flash effect
    for (int i = 0; i < 3; i++) {
        StickCP2.Display.fillScreen(WHITE);
        delay(50);
        StickCP2.Display.fillScreen(TFT_NAVY);
        delay(50);
    }
}

void showAnswer() {
    int index = random(numResponses);
    const char* answer = responses[index];
    
    StickCP2.Display.fillScreen(TFT_NAVY);
    
    // Draw triangle background
    StickCP2.Display.fillTriangle(120, 10, 30, 120, 210, 120, TFT_BLUE);
    StickCP2.Display.drawTriangle(120, 10, 30, 120, 210, 120, WHITE);
    
    // Display answer with word wrap
    StickCP2.Display.setTextColor(WHITE);
    StickCP2.Display.setTextSize(2);
    StickCP2.Display.setTextWrap(true);
    
    // Center text in triangle area
    StickCP2.Display.setCursor(45, 50);
    
    // Manual word wrap for better centering
    String text = String(answer);
    if (text.length() > 12) {
        int space = text.lastIndexOf(' ', 12);
        if (space == -1) space = 12;
        StickCP2.Display.setCursor(45, 45);
        StickCP2.Display.println(text.substring(0, space));
        StickCP2.Display.setCursor(45, 70);
        StickCP2.Display.println(text.substring(space + 1));
    } else {
        StickCP2.Display.setCursor(45, 55);
        StickCP2.Display.println(text);
    }
    
    // Instructions at bottom
    StickCP2.Display.setTextSize(1);
    StickCP2.Display.setCursor(55, 128);
    StickCP2.Display.print("M5 to reset | Shake");
}