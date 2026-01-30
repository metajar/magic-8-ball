# Magic 8 Ball - M5StickC Plus 2

A classic Magic 8 Ball fortune-telling toy implemented on the M5StickC Plus 2. Shake the device to reveal your answer!

## Features

- **Shake to Reveal** - Uses the built-in accelerometer to detect shaking
- **20 Classic Responses** - Authentic Magic 8 Ball answers (10 positive, 5 neutral, 5 negative)
- **Animated Reveal** - Triangle reveal animation mimicking the real toy
- **Battery Monitor** - Hold the top button to check battery status
- **Visual Feedback** - Colorful shaking animation while "thinking"

## Controls

| Button | Action |
|--------|--------|
| **Shake** | Get a new fortune |
| **M5 Button (Front)** | Reset to the "8" screen |
| **Top Button (Hold)** | Display battery status |

## How It Works

1. The device displays the iconic "8" on startup
2. Shake the device to ask your question
3. Watch the "Thinking..." animation
4. A triangle appears with your answer (just like the real toy!)
5. Press M5 to reset and ask another question

## Hardware Requirements

- M5StickC Plus 2

## Installation

1. Install [PlatformIO](https://platformio.org/) or Arduino IDE with M5Stack board support
2. Install the `M5StickCPlus2` library
3. Flash the code to your device

## Dependencies

```ini
lib_deps = m5stack/M5StickCPlus2
```

## Configuration

The shake sensitivity can be adjusted by modifying the threshold value:

```cpp
float shakeThreshold = 1.8;  // Lower = more sensitive
```

## Responses

The app includes all 20 traditional Magic 8 Ball responses:

**Positive (10):** "It is certain", "Without a doubt", "Yes, definitely", etc.

**Neutral (5):** "Reply hazy, try again", "Ask again later", "Cannot predict now", etc.

**Negative (5):** "Don't count on it", "My reply is no", "Outlook not so good", etc.

## License

MIT