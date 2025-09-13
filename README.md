
# ELK Sensors Pipeline (Batch + Near Real-Time)

Proyecto con **Logstash + Elasticsearch + Kibana (7.17.10)** para ingestar lecturas de sensores en dos flujos:
- **Batch:** archivos CSV históricos desde `data/batch/`.
- **Near real-time (RT):** eventos JSON vía **HTTP POST** al input de Logstash (puerto 8080).
- Visualización en **Kibana** con un dashboard simple.

## 1. Requisitos
- Docker Desktop
- Puertos libres: 9200 (ES), 5601 (Kibana), 8080 (Logstash HTTP), 9600 (Logstash API)
- Git (opcional, para clonar y versionar)

## 2. Estructura del repo

elk-sensors/
├─ docker-compose.yml
├─ logstash/
│ ├─ config/
│ │ └─ pipelines.yml
│ └─ pipeline/
│ ├─ pipeline_batch.conf
│ └─ pipeline_rt_http.conf
├─ data/
│ └─ batch/
│ └─ sensors_YYYY_MM_DD.csv # CSV de ejemplo
├─ rt_producer/
│ └─ send_sensors_http.py # simulador RT opcional
├─ scripts/
│ └─ smoke_tests.md
└─ docs/
├─ arquitectura.md
├─ problemas_y_soluciones.md
└─ presentacion_12min.md


## 3. Puesta en marcha
1) Levantar el stack:

docker compose up -d


2) Verificar servicios:

docker ps
curl http://localhost:9200         # Elasticsearch


3) Revisar Logstash:

docker logs -f elk-logstash


Debes ver que arrancan dos pipelines: sensors_batch y sensors_rt_http.

## 4. Ingesta Batch (CSV)

1) Copia un CSV a data/batch/ con cabecera:

sensor_id,ts,temperature,humidity,site
s-001,2025-09-12 08:00:00,23.1,0.52,plant-1
s-002,2025-09-12 08:05:00,24.0,0.50,plant-2


2) Verifica documentos en ES:

curl "http://localhost:9200/sensors-batch-*/_count?pretty"

## 5. Ingesta Near Real-Time (HTTP)

Envío de prueba:

# PowerShell
$body = @{ sensor_id="s-003"; event_time="2025-09-12 20:55:00"; temperature=24.8; humidity=0.58; site="plant-1"} | ConvertTo-Json
Invoke-RestMethod -Method Post -Uri "http://localhost:8080" -ContentType "application/json" -Body $body


o con curl (CMD):

curl -X POST http://localhost:8080 ^
  -H "Content-Type: application/json" ^
  -d "{ \"sensor_id\":\"s-003\", \"event_time\":\"2025-09-12 20:55:00\", \"temperature\":24.8, \"humidity\":0.58, \"site\":\"plant-1\" }"


Simulador opcional:

pip install requests
python rt_producer/send_sensors_http.py

## 6. Kibana (Dashboard)

Abrir http://localhost:5601

Crear Data Views:

sensors-batch-* con @timestamp

sensors-rt-* con @timestamp

Visualizaciones sugeridas:

Línea (RT): Count por @timestamp, breakdown por site.

Guardar como “Sensors – Batch & RT”.

## 7. Opcional: Tercera fuente (Arduino + Ethernet)

Enviar un POST con JSON al endpoint de Logstash:

POST http://<TU_HOST>:8080
Content-Type: application/json

{"sensor_id":"s-arduino-01","event_time":"2025-09-12 20:55:00","temperature":25.2,"humidity":0.55,"site":"plant-1"}

## 8. Limpieza
docker compose down


Para borrar datos de ES:

docker volume rm elk-sensors_esdata

## 9. Licencia

Uso académico/educativo.


