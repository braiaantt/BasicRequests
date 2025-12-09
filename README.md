# 🔌 BasicRequests – Librería de Networking para Qt

**BasicRequests** es una librería diseñada para simplificar el consumo de APIs dentro de aplicaciones Qt.
Fue hecha para aplicaciones sencillas que no requieren de un manejo profundo de QNetworkAccessManager y QNetworkReply.

---

## 📌 Descripción general

La librería encapsula la complejidad habitual del manejo de `QNetworkReply`, ofreciendo:

- un punto único para armar solicitudes HTTP,
- señales de éxito o error,
- manejo automático del ciclo de vida de `QNetworkReply`,
- y una API fácil de usar para aplicaciones Qt pequeñas.

---

## ✨ Características actuales

### ✔️ Requests simplificados
Incluye métodos básicos para consumir APIs:

```cpp
post(endpoint, body, headers)
postMultipart(endpoint, multipart, headers)
get(endpoint, headers)
put(endpoint, body, headers)
deleteResource(endpoint, headers)
```

### ✔️ Señales centralizadas

La librería emite señales globales:

```cpp
requestSuccess(QNetworkReply*)

requestError(QNetworkReply*)
```

Esto permite que el usuario no necesite conectar cada reply manualmente ni procesar su ciclo de vida. Devuelve la reply completa para que pueda acceder a propiedades, headers, etc.

### ✔️ Manejo automático de memoria

Por defecto, las replies se destruyen al finalizar:

```cpp
autoDeleteReply = true
```

Si la aplicación requiere gestionarlas manualmente, el usuario puede desactivarlo.

### ✔️ Construcción automática de URLs

La librería combina `hostName` + route, garantizando rutas válidas sin importar si el usuario agrega o no “/”.

---

## 🛠️ Consideraciones de uso

- **Host obligatorio:**  
  Antes de realizar cualquier solicitud, es necesario configurar un `HostName`. La librería construye internamente la URL final combinando el host con la ruta de cada request.

- **Manejo automático de QNetworkReply:**  
  Por defecto, la librería elimina automáticamente las replies una vez procesadas.  
  El usuario puede desactivar esta funcionalidad mediante `setAutoDeleteReply(false)` si desea administrar manualmente el ciclo de vida de cada reply.

- **Integración con el sistema de objetos de Qt:**  
  La clase hereda de `QObject` de modo que la instancia pueda recibir un `parent`, utilizando el sistema de memoria padre–hijo de Qt para una gestión más segura y limpia de recursos.

- **Identificador opcional de request:**  
  Cada método (`get`, `post`, `put`, `deleteResource`, etc.) permite incluir un entero como identificador.  
  Esto resulta útil en aplicaciones pequeñas donde se manejan todas las respuestas en un único slot y se necesita distinguir a qué solicitud corresponde cada reply.

---

# 🚀 Implementaciones futuras

El objetivo de esta evolución es permitir que cada solicitud HTTP pueda devolver objetos fuertemente tipados, con soporte para:

- **Modelos globales** por instancia  
- **Overrides específicos por request**  
- **Diferenciación entre errores de red, errores HTTP y success**  

Este diseño aporta flexibilidad, claridad y un mejor flujo al consumir APIs desde aplicaciones Qt.

---

## 🧱 Concepto fundamental

Cada request puede tener su propio modelo, pero también existe la posibilidad de definir modelos globales que se aplicarán automáticamente.

El orden de prioridad es:

1. **Modelo definido en la request**  
2. **Modelo global configurado en la instancia**  
3. **Fallback:** devolver JSON crudo o el `QNetworkReply`

Esto evita configuraciones excesivas y permite un comportamiento consistente en toda la aplicación.

---

# 🌐 Niveles de Configuración

## 1. **Modelos Globales (Defaults)**

Se configuran una vez y aplican a todas las solicitudes:

- Modelo para respuestas exitosas (`2xx`)  
- Modelo para errores HTTP (`4xx` / `5xx`)

Ejemplo conceptual:

- `setDefaultSuccessModel<StandardResponse>()`  
- `setDefaultErrorModel<ApiError>()`

---

## 2. **Modelos por Request (Overrides)**

Una request puede definir sus propios modelos, ignorando los globales:

- `post<LoginSuccess>()`  
- `post<LoginSuccess, LoginError>()`  

Esto permite personalizar el comportamiento cuando una solicitud requiere un modelo diferente al estándar.

---

# 🔀 Flujo Interno de Resolución de Modelo

Cuando una reply finaliza, BasicRequests evalúa:

1. **¿La request especificó un SuccessModel?**  
   → Sí: se parsea la respuesta usando ese modelo.

2. **¿No especificó modelo, pero existe un DefaultSuccessModel?**  
   → Sí: se usa el modelo global.

3. **¿No existe ningún modelo aplicable?**  
   → Se devuelve JSON crudo o el `QNetworkReply`.

El mismo flujo aplica para errores HTTP (ErrorModel).

---

# ⚡ División de resultados

El nuevo sistema separa claramente tres tipos de resultado, emitiendo señales distintas:

### ✔ 1. **Success (200–299)**  
- Se parsea usando el modelo correspondiente (local o global)  
- Se emite: `requestSuccess(model)`  

### ✔ 2. **Error HTTP (400–599)**  
- El servidor respondió, pero con un error  
- Se intenta parsear usando el modelo correspondiente  
- Se emite: `requestHttpError(errorModel)`  

### ✔ 3. **Network Error**  
- No hubo respuesta del servidor  
- Se emite: `requestNetworkError(message)`  

Esta separación permite un manejo profesional y claro del flujo de red.

---

# 🧩 Ventajas del nuevo diseño

- **Tipado fuerte:** las respuestas llegan como objetos de modelo.  
- **Menos boilerplate:** no se parsea JSON manualmente.  
- **Flexible:** modelo global + override por request.  

---
