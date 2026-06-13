from flask import Flask, render_template, jsonify
import psycopg2
from datetime import datetime

app = Flask(__name__)

DB_CONFIG = {
    "host": "localhost",
    "port": 5434,
    "user": "postgres",
    "password": "postgres",
    "database": "postgres"
}

def get_db_connection():
    return psycopg2.connect(**DB_CONFIG)

@app.route('/')
def index():
    return render_template('index.html')

@app.route('/data')
def get_data():
    try:
        conn = get_db_connection()
        cur = conn.cursor()
        # Selecionando apenas time e temperature conforme a nova estrutura
        cur.execute("SELECT time, temperature FROM Temp ORDER BY time ASC")
        rows = cur.fetchall()
        cur.close()
        conn.close()

        data = []
        if rows:
            for i, row in enumerate(rows):
                data.append({
                    "time": f"{i}s", # Mantendo o formato de segundos solicitado
                    "temperature": row[1] # row[0] é time, row[1] é temperature
                })
        
        return jsonify(data)
    except Exception as e:
        print(f"Error fetching data: {e}")
        return jsonify([])

if __name__ == '__main__':
    app.run(debug=True, port=5000)
