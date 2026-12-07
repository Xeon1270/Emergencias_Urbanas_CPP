# Datos iniciales de la ciudad simulada

Los cuatro archivos CSV documentan la ciudad que se incluye en `src/datos.cpp`.
Se generaron a partir de los datos literales del proyecto, **no son una fuente externa ni un formato de entrada activo**.

**Importante:** la aplicación actual obtiene los datos de la función `cargarDatos()` en `src/datos.cpp`.
Modificar estos CSV **no cambia** la ciudad durante la ejecución. Para alterar calles desde la aplicación se utilizan los controles de la interfaz.

- `ubicaciones.csv`: veinte vértices, identificados de 0 a 19.
- `calles.csv`: treinta y una aristas no dirigidas; el tiempo está en minutos y el costo en miles de pesos simulados.
- `unidades.csv`: seis recursos con tipo, ubicación y disponibilidad.
- `incidentes.csv`: cinco eventos ficticios y el tipo de unidad que pueden atenderlos.

Los datos no representan calles reales ni tiempos verificados sobre una ciudad existente.
