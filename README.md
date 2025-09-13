# ELK Sensors Pipeline (batch + near real-time)

Proyecto mínimo con Logstash + Elasticsearch + Kibana.

- **Batch**: lectura de CSV en data/batch/
- **Near real-time**: endpoint HTTP de Logstash (puerto 8080) recibiendo JSON
- **Visualización**: Kibana con dashboards sencillos

## Cómo correr
1. docker compose up -d
2. Ir a [http://localhost:5601](http://localhost:5601) para Kibana
3. Enviar datos batch (CSV en data/batch/) o datos RT (POST JSON a Logstash)
