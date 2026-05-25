# ESP32 Alexa Smart Lighting 💡

> Firmware para un sistema de iluminación inteligente de dos canales basado en ESP32, integrado con Amazon Alexa mediante Sinric Pro para control domótico por voz.

## 📋 Descripción del Proyecto

Este repositorio contiene la implementación de software para transformar luminarias convencionales en dispositivos inteligentes (Smart Home). Utilizando un microcontrolador ESP32 y la plataforma Sinric Pro, el sistema establece una conexión segura por WebSockets para recibir comandos de voz desde el ecosistema de Amazon Alexa o desde la aplicación móvil, controlando de manera independiente dos módulos de relevadores.

### ✨ Características Principales

* **Control por Voz:** Integración nativa con Amazon Alexa (y compatible con Google Home vía Sinric Pro).
* **Gestión Independiente:** Control de dos cargas eléctricas (focos) de manera asíncrona.
* **Monitoreo de Estado:** Reporte en tiempo real del estado de los dispositivos a la nube.
* **Baja Latencia:** Uso de WebSockets para una respuesta casi instantánea.

---

## 🛠️ Materiales Necesarios

* **Microcontrolador:** Placa de desarrollo ESP32 (e.g., NodeMCU-32S, ESP32 DevKitC).
* **Actuador:** Módulo de Relevadores de 2 canales (Operación a 5V).
* **Carga:** 2x Sockets estándar y 2x Focos (Lámparas de Corriente Alterna).
* **Conectividad:** Cables Dupont (Macho-Hembra / Hembra-Hembra).
* **Alimentación:** Fuente de poder de 5V para el ESP32 (Cable Micro-USB o USB-C).

---

## 🔌 Conexiones Físicas (Pinout)

> [!WARNING]
> **Peligro de Alto Voltaje:** Este proyecto requiere manipular corriente alterna (110V/220V). Asegúrate de que el circuito esté completamente desconectado de la red eléctrica antes de realizar o modificar cualquier conexión en los relevadores o sockets. Aísla correctamente las terminales.

| Componente (ESP32) | Pin / Terminal | Módulo Relay | Función / Notas |
| --- | --- | --- | --- |
| `VIN / 5V` | ➡️ | `VCC` | Alimentación del módulo de relays. |
| `GND` | ➡️ | `GND` | Tierra común lógica. |
| `GPIO 14` | ➡️ | `IN1` | Señal de control para Lámpara 1. |
| `GPIO 27` | ➡️ | `IN2` | Señal de control para Lámpara 2. |

> [!TIP]
> La lógica de activación (`Active LOW` o `Active HIGH`) depende del fabricante de tu módulo de relevadores. El código fuente de este repositorio contempla ejemplos para ambos casos en las funciones `onPowerState1` y `onPowerState2`.

---

## ⚙️ Instalación y Configuración

### 1. Preparar el Entorno

Asegúrate de tener instalado el [Arduino IDE](https://www.arduino.cc/en/software) con el soporte para tarjetas ESP32 configurado. Instala las siguientes librerías desde el Gestor de Librerías:

* `SinricPro` (v2.9.0 o superior)
* `WebSockets` (por Markus Macckel)

### 2. Clonar el Repositorio

Descarga el código fuente a tu entorno de desarrollo local:

```bash
git clone https://github.com/JuanEnC/esp32-alexa-smart-lighting.git
cd esp32-alexa-smart-lighting
```

### 3. Configurar Credenciales

Abre el archivo `firmware/firmware.ino`. Debes reemplazar las constantes de red y de la API con tus propios datos:

> [!IMPORTANT]
> Nunca hagas *commit* de tus contraseñas o tokens en repositorios públicos. Mantén estas variables seguras.

```cpp
// Sinric Pro Credentials
#define APP_KEY    "TU_APP_KEY"
#define APP_SECRET "TU_APP_SECRET"
#define ID_LUZ_1   "TU_DEVICE_ID_1"
#define ID_LUZ_2   "TU_DEVICE_ID_2"

// Network Configuration
const char* ssid = "TU_WIFI_SSID";
const char* password = "TU_WIFI_PASSWORD";
```

### 4. Flujo de Trabajo en Sinric Pro

1. Crea una cuenta en [Sinric Pro](https://sinric.pro/).
2. Añade dos nuevos dispositivos y selecciona el tipo **Smart Switch**.
3. Copia los IDs generados y las credenciales globales (App Key y App Secret) al código fuente.

### 5. Integración con Alexa

> [!NOTE]
> Para que los dispositivos aparezcan en tu aplicación de Alexa:
> 1. Ve a la app de Alexa > **Skills y juegos**.
> 2. Busca y activa la Skill **"Sinric Pro"**.
> 3. Inicia sesión con tus credenciales de Sinric.
> 4. Dile a tu asistente: *"Alexa, descubre mis dispositivos"*.
> 
>
