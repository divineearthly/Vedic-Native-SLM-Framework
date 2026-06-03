import os
import time
import random
import subprocess
from datetime import datetime

AKASHIC_RECORD = "barak_valley_agri.txt"
RAG_SCRIPT = "./kavach_rag.sh"

print("[▀] Initializing Krishi Veda Autonomous Edge Daemon...")
print("[▀] Sovereign Intelligence Node: ACTIVE. Cloud connectivity: DISABLED.\n")

while True:
    # 1. Simulate Local Hardware Sensor Reading
    # (In production, this would read from serial/USB/Bluetooth soil probes)
    moisture = random.randint(70, 95)
    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")

    # 2. Append Data to the Offline Ledger
    if moisture > 85:
        log_entry = f"[{timestamp}] SENSOR LOG: Soil moisture at {moisture}%. CRITICAL: Waterlogging threshold exceeded in local catchment."
    else:
        log_entry = f"[{timestamp}] SENSOR LOG: Soil moisture at {moisture}%. Status nominal."

    with open(AKASHIC_RECORD, "a") as f:
        f.write(log_entry + "\n")

    print(f"[~] {timestamp} | Sensor Data Logged: {moisture}% moisture.")

    # 3. Autonomous Threat Analysis Loop
    # Only spend CPU cycles and battery power if the data looks dangerous
    if moisture > 85:
        print("[!] Anomaly detected. Waking Sovereign Engine for analysis...")
        
        prompt = "A new sensor log indicates a critical threshold has been exceeded. According to the document, what is the moisture percentage and what physical actions must the farmers take?"
        
        # Execute the C++ binary via the Kavach RAG wrapper
        result = subprocess.run([RAG_SCRIPT, AKASHIC_RECORD, prompt], capture_output=True, text=True)
        
        # Parse the terminal output to isolate the engine's response
        output = result.stdout
        
        # Extract the text generated after the final prompt separator
        if '>' in output:
            ai_response = output.split('>')[-2].strip()
        else:
            ai_response = "Engine parsing error."
            
        print(f"\n================ KRISHI VEDA ALERT ================\n{ai_response}\n===================================================\n")
    else:
        print("[✓] Conditions normal. Engine remains in low-power resting state.\n")

    # 4. Rest before the next polling cycle
    time.sleep(15)
