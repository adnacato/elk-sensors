import json, random, time
from datetime import datetime
import requests

URL = "http://localhost:8080"

SENSORS = ["s-001","s-002","s-003"]
SITES   = ["plant-1","plant-2"]

def make_event():
    return {
        "sensor_id":  random.choice(SENSORS),
        "event_time": datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S"),
        "temperature": round(random.uniform(18.0, 30.0), 2),
        "humidity":    round(random.uniform(0.30, 0.75), 2),
        "site":        random.choice(SITES),
    }

if __name__ == "__main__":
    print("Enviando eventos a Logstash HTTP… Ctrl+C para salir.")
    while True:
        evt = make_event()
        r = requests.post(URL, json=evt, timeout=5)
        print(r.status_code, evt)
        time.sleep(2)
