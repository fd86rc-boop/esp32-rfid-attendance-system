# 🛡️ Sistema de Control de Asistencias IoT - Empresa Guimo

![ESP32](https://img.shields.io/badge/Hardware-ESP32-blue)
![C++](https://img.shields.io/badge/Firmware-C%2B%2B-00599C)
![Python](https://img.shields.io/badge/Backend-Python_Flask-yellow)
![MySQL](https://img.shields.io/badge/Database-MySQL-lightgrey)

Sistema integral de control de acceso y registro de asistencias desarrollado bajo una arquitectura IoT Cliente-Servidor. Diseñado para la Empresa Guimo (Ambato, Ecuador - 2026), el sistema integra lectura de tarjetas RFID, procesamiento en el borde (Edge Computing) y visualización de datos en tiempo real mediante un Dashboard Web.

## 🚀 Características Principales
* **Lectura RFID Rápida:** Autenticación mediante tarjetas pasivas (13.56 MHz) con el módulo MFRC522.
* **Interfaz HMI Integrada:** Feedback visual mediante pantalla TFT ST7789 y LEDs indicadores de estado.
* **Sincronización NTP:** Reloj en pantalla sincronizado por internet para la zona horaria UTC-5.
* **API REST Local:** Servidor en Python (Flask) encargado de la ingesta de datos vía HTTP POST.
* **Dashboard Web:** Panel administrativo responsivo construido con Bootstrap para visualizar registros en vivo.

## 🛠️ Tecnologías y Hardware Utilizado
* **Microcontrolador:** Placa IdeaSpark ESP32 1.14"
* **Sensor:** Lector RFID RC522 (Bus SPI)
* **Backend:** Python 3.x (Flask, mysql-connector-python)
* **Base de Datos:** MySQL
* **Frontend:** HTML5, CSS3, Bootstrap 5

## 📂 Estructura del Repositorio
- `/arduino_esp32`: Código fuente del firmware (C++) para el microcontrolador.
- `/servidor_python`: Script del servidor web y API REST.
- `/base_de_datos`: Script SQL para inicializar la tabla de registros.
- `/documentacion`: Manual técnico, manual de usuario y esquemas de conexión.

## ⚙️ Puesta en Marcha Rápida
1. Flashear el código `.ino` en el ESP32, configurando previamente las credenciales WiFi y la IP local del servidor.
2. Inicializar la base de datos importando el archivo `esquema.sql` en MySQL.
3. Instalar las dependencias de Python: `pip install flask mysql-connector-python`
4. Ejecutar el servidor: `python servidor.py`
5. Acceder al dashboard desde un navegador web mediante `http://<IP_LOCAL>:5050`

---
*Desarrollado por Ing. Fabian Rivas - 2026*
