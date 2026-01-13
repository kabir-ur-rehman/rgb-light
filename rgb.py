import blynklib
import speech_recognition as sr

BLYNK_AUTH = "YOUR_AUTH_TOKEN"  # same jo ESP32 me use hua hai
blynk = blynklib.Blynk(BLYNK_AUTH)

def listen():
    r = sr.Recognizer()
    with sr.Microphone() as source:
        print("\n🎤 Say command (auto / manual / red / blue / green):")
        audio = r.listen(source)
    try:
        return r.recognize_google(audio).lower()
    except:
        return ""

while True:
    cmd = listen()
    if "manual" in cmd:
        print("→ Switching to MANUAL")
        blynk.virtual_write(0, 1)
    elif "auto" in cmd:
        print("→ Switching to AUTO")
        blynk.virtual_write(0, 0)
    elif "red" in cmd:
        print("→ Voice RED ON")
        blynk.virtual_write(4, 1)
    elif "blue" in cmd:
        print("→ Voice BLUE ON")
        blynk.virtual_write(5, 1)
    elif "green" in cmd:
        print("→ Voice GREEN ON")
        blynk.virtual_write(6, 1)
    blynk.run()
