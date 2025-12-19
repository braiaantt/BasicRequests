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

## ❗ Problema actual

Actualmente, **BasicRequests** facilita el envío de solicitudes HTTP, pero el resultado de cada request es un `QNetworkReply` crudo.

En aplicaciones pequeñas esto es suficiente, pero a medida que la aplicación crece comienzan a aparecer problemas comunes:

- parsear JSON manualmente en cada request  
- dificultad para detectar errores globales (por ejemplo, token vencido)  
- imposibilidad de pre-procesar la respuesta de forma centralizada antes de que llegue a la lógica de negocio  
- duplicación de lógica entre distintas requests  
- acoplamiento entre la lógica de red y la lógica de la aplicación  

Estos problemas hacen que el código de consumo de APIs se vuelva repetitivo, frágil y difícil de mantener.

## 💡 Solución propuesta

La librería evolucionará incorporando dos nuevas entidades:

- **`ApiReply`**: interpreta una respuesta HTTP
- **`ApiReplyConfig`**: define defaults compartidos y crea `ApiReply` preconfigurados

## 🧩 ApiReply

`ApiReply` envuelve el `QNetworkReply` retornado por `BasicRequests` y permite:

- parseo automático de modelos  
- separación clara de resultados  
- agregar middlewares
- señales tipadas  

Ejemplo básico:

```cpp
QNetworkReply *reply = basicRequests.post("/login", body);

ApiReply apiReply = ApiReply::from(reply)
    .successModel<LoginResponse>()
    .errorModel<ApiError>();
```

## ⚡ Señales de resultado

ApiReply emite una sola de las siguientes señales:

```cpp
void success(const LoginResponse& data);
void httpError(const ApiError& error);
void networkError(const QString& message);
```

Entonces:

```cpp
connect(apiReply, &ApiReply::success, this,
        [](const LoginResponse& data) {
            // respuesta OK
        });

connect(apiReply, &ApiReply::httpError, this,
        [](const ApiError& error) {
            // error devuelto por la API
        });

connect(apiReply, &ApiReply::networkError, this,
        [](const QString& msg) {
            qDebug() << msg;
        });
```

## 🌐 ApiReplyConfig (Defaults compartidos)

ApiReplyConfig permite centralizar configuración común y evitar repetición:

- middlewares compartidos
- modelos por defecto
- creación de ApiReply listos para usar

```cpp
ApiReplyConfig config;
config.addMiddleware(new RefreshAccessToken());
config.setDefaultErrorModel<ApiError>();

QNetworkReply *reply = basic.get("/users");
ApiReply apiReply = config.create(reply);

```

## 🔁 Overrides por request

Si se crea una instancia de `ApiReply` usando el `ApiReplyConfig` y este tiene un modelo de respuesta por `default`, igualmente se le puede configurar un modelo de respuesta al ApiReply ignorando o `reemplazando` el modelo de respuesta del ApiReplyConfig

```cpp
auto apiReply = config.create(reply)
    ->successModel<UserList>()
    ->errorModel<UsersError>();
```

El uso de ApiReplyConfig es opcional: el usuario puede crear ApiReply manualmente si lo desea.

## 🔌 Middlewares

ApiReply permite ejecutar lógica reutilizable antes de emitir señales:

```cpp
apiReply->addMiddleware(new LoggingMiddleware());
apiReply->addMiddleware(new AuthRefreshMiddleware());
```

## 📦 Respuesta por defecto (JSON)

Cuando no se define un *response model* explícito, **ApiReply devuelve automáticamente la respuesta como JSON**.

Este comportamiento sigue los patrones habituales de APIs REST, donde el protocolo de comunicación estándar es **JSON**.

- Si se define un `successModel`, la respuesta se parsea a ese modelo.
- Si no se define ningún modelo, la respuesta se expone como JSON crudo.
- El mismo criterio aplica para errores HTTP.

Ejemplo sin modelo:

```cpp
auto reply = basic.get("/status");

auto apiReply = config.create(reply);

connect(apiReply, &ApiReply::success, this,
        [](const QJsonObject& json) {
            qDebug() << json;
        });
```

## 🧠 Beneficios

- señales claras y tipadas
- menos parseo manual de JSON
- menor duplicación de lógica
- separación estricta de responsabilidades
- diseño escalable sin complejidad innecesaria
