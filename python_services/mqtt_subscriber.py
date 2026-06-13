import paho.mqtt.client as mqtt
import psycopg2
import time
from datetime import datetime

# DB Configuration
DB_CONFIG = {
    "host": "localhost",
    "port": 5434,
    "user": "postgres",
    "password": "postgres",
    "database": "postgres"
}

# MQTT Configuration
MQTT_BROKER = "broker.hivemq.com"
MQTT_PORT = 1883
MQTT_TOPIC = "Unisinos/Micro/Envia"

def connect_db():
    try:
        conn = psycopg2.connect(**DB_CONFIG)
        return conn
    except Exception as e:
        print(f"Error connecting to DB: {e}")
        return None

def init_db():
    conn = connect_db()
    if conn:
        cur = conn.cursor()
        cur.execute("""
            CREATE TABLE IF NOT EXISTS Temp (
                day VARCHAR(10),
                time VARCHAR(8),
                temperature FLOAT
            );
        """)
        conn.commit()
        cur.close()
        conn.close()
        print("Database initialized.")

def on_connect(client, userdata, flags, rc):
    print(f"Connected to MQTT Broker with result code {rc}")
    client.subscribe(MQTT_TOPIC)

def on_message(client, userdata, msg):
    try:
        temp_value = float(msg.payload.decode())
        print(f"Received temperature: {temp_value}")
        
        now = datetime.now()
        day = now.strftime("%d-%m-%Y")
        current_time = now.strftime("%H:%M:%S")
        
        conn = connect_db()
        if conn:
            cur = conn.cursor()
            # Inserindo apenas time (via NOW()) e temperature conforme solicitado
            cur.execute(
                "INSERT INTO Temp (time, temperature) VALUES (NOW(), %s)",
                (temp_value,)
            )
            conn.commit()
            
            if temp_value >= 80.0:
                print("Threshold reached (80°C). Waiting 10 seconds to clear database...")
                time.sleep(10)
                cur.execute("DELETE FROM Temp")
                conn.commit()
                print("Database cleared. Restarting process.")
                
            cur.close()
            conn.close()
            
    except Exception as e:
        print(f"Error processing message: {e}")

if __name__ == "__main__":
    init_db()
    
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = on_message
    
    print(f"Connecting to broker {MQTT_BROKER}...")
    client.connect(MQTT_BROKER, MQTT_PORT, 60)
    
    client.loop_forever()
