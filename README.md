<img width="1850" height="850" alt="image" src="https://github.com/user-attachments/assets/6f86d94b-ec3a-439f-b303-e689683a27b7" /># Finger-Press

### Cuantificación de fuerza e individuación digital en rehabilitación de mano post-ACV

Dispositivo electrónico interactivo para la evaluación y rehabilitación funcional de la mano en pacientes que han sufrido un accidente cerebrovascular (ACV).

## 1. Descripción del proyecto

Finger-Press nace de la idea de desarrollar un dispositivo electrónico que permita complementar las terapias convencionales de rehabilitación de la mano en pacientes post-ACV, incorporando una experiencia más dinámica, interactiva y cuantificable.

El dispositivo consiste en un piano en miniatura, fabricado mediante impresión 3D, que incorpora cinco teclas, cada una asociada a un sensor de fuerza FSR. Estos sensores permiten evaluar de manera independiente la fuerza ejercida por cada dedo.

El sistema cuenta con cinco luces LED que se encienden de manera aleatoria durante las rondas de rehabilitación, indicando al usuario qué tecla debe presionar. Durante cada ejercicio, se registra la intensidad de fuerza aplicada, el tiempo de reacción y las posibles activaciones involuntarias de los demás dedos.

Además, decidimos incorporar estímulos sonoros mediante la reproducción de fragmentos musicales desde el computador, buscando incentivar la participación del usuario y generar una experiencia más entretenida durante la rehabilitación.

## 2. Objetivos del proyecto

### Objetivo general

Diseñar e implementar un prototipo electrónico interactivo capaz de detectar, registrar y visualizar de manera independiente la fuerza ejercida por los dedos durante ejercicios guiados, con el propósito de apoyar la evaluación y rehabilitación funcional de la mano en pacientes post-ACV.

### Objetivos específicos

- Evaluar la fuerza ejercida por cada dedo mediante sensores FSR.
- Registrar la intensidad máxima de fuerza alcanzada durante los ejercicios.
- Detectar posibles activaciones involuntarias de otros dedos.
- Registrar el tiempo de reacción del usuario frente a un estímulo visual.
- Implementar una secuencia de luces LED que indique al usuario qué tecla debe presionar.
- Incorporar estímulos sonoros para generar una experiencia interactiva.
- Visualizar los resultados obtenidos durante cada sesión de rehabilitación.
- Adquirir conocimientos prácticos sobre el diseño, fabricación y ensamblaje de una placa de circuito impreso (PCB), utilizando KiCad.
- Desarrollar habilidades de programación de microcontroladores e integración de sistemas electrónicos, mecánicos y de software.
- Aplicar conocimientos de modelación e impresión 3D para desarrollar un prototipo funcional.

## 3. Estado y versión del proyecto

**Versión presentada:** Finger-Press Web y prototipo funcional.

**Archivo principal:** `FingerPressWeb.ino`.

A lo largo del desarrollo del proyecto realizamos distintas modificaciones en nuestra propuesta inicial. Originalmente, Finger-Press consistía en un guante con sensores FSR ubicados en las yemas de los dedos. Sin embargo, decidimos modificar su estructura y desarrollar un piano en miniatura, facilitando la incorporación de los componentes electrónicos y evitando algunas dificultades relacionadas con el tamaño de las manos de los usuarios.

Actualmente, contamos con un prototipo que integra el diseño mecánico, la electrónica, el firmware y el software en un mismo sistema.

### Funcionalidades implementadas

- Estructura del piano fabricada mediante impresión 3D.
- Mecanismo de pivote para transmitir la fuerza hacia los sensores FSR.
- Adquisición y procesamiento de las señales de cinco sensores FSR.
- Control de cinco luces LED.
- Selección aleatoria de la tecla objetivo.
- Sesiones de rehabilitación de 20 rondas.
- Registro de la intensidad máxima de fuerza por ronda.
- Registro del tiempo de reacción.
- Detección de posibles activaciones involuntarias.
- Comunicación inalámbrica mediante Wi-Fi.
- Servidor web integrado en la ESP32.
- Selección y carga de archivos musicales en formato MP3.
- Reproducción de fragmentos musicales asociados a las presiones correctas.
- Visualización de los resultados y resumen final de la sesión.

### Aspectos pendientes y futuras mejoras

- Optimizar el mecanismo de movimiento y retorno de las teclas.
- Mejorar la resistencia y durabilidad de los componentes mecánicos.
- Realizar una calibración con fuerzas conocidas para expresar las mediciones en Newton.
- Validar la precisión y repetibilidad de los sensores.
- Mejorar la adaptabilidad ergonómica del dispositivo.
- Ampliar las herramientas de visualización gráfica de los datos.
- Implementar un almacenamiento permanente de los resultados.
- Evaluar el funcionamiento del dispositivo en pacientes post-ACV.

## 4. Arquitectura del sistema

El funcionamiento de Finger-Press se basa en la integración de cuatro elementos principales: el sistema mecánico, la electrónica, el firmware y el software. Cada uno cumple una función específica que permite transformar la fuerza ejercida por el usuario en información que puede ser registrada y visualizada.

### Sistema mecánico

Corresponde a la estructura del piano, diseñada en Fusion y fabricada mediante impresión 3D. Cada tecla cuenta con un mecanismo que permite transmitir la fuerza ejercida por el usuario hacia su respectivo sensor FSR.

Durante el desarrollo del prototipo, nos encontramos con algunas dificultades relacionadas con el movimiento de las teclas. Debido a la ausencia de un mecanismo tipo clicker, decidimos utilizar materiales complementarios, como bombillas y palitos de madera, para generar un pivote que permitiera el contacto entre la tecla y el sensor.

### Electrónica

La electrónica se encarga principalmente de adquirir las señales físicas generadas por el usuario.

Cuando se ejerce presión sobre un sensor FSR, su resistencia eléctrica disminuye. Esta variación de resistencia se transforma en una señal de voltaje mediante un circuito con una resistencia fija, permitiendo que la señal sea adquirida por las entradas analógicas de la ESP32.

Además, el circuito incorpora cinco luces LED que funcionan como indicadores visuales durante las rondas de rehabilitación.

### Firmware

El firmware corresponde al código programado en la ESP32 y permite establecer la comunicación entre los componentes electrónicos y el software.

Sus principales funciones son:

- Adquirir las señales analógicas de los sensores FSR.
- Realizar una puesta a cero inicial de los sensores.
- Procesar las mediciones obtenidas.
- Comparar las señales con los umbrales de activación establecidos.
- Seleccionar aleatoriamente la tecla objetivo.
- Controlar las luces LED.
- Registrar los datos correspondientes a cada ronda.
- Transmitir la información a la interfaz web mediante Wi-Fi.

### Software

El software consiste en una interfaz web desarrollada mediante HTML, CSS y JavaScript, incorporada directamente en el código de la ESP32.

Esta interfaz permite seleccionar una canción, visualizar los resultados obtenidos durante las rondas y acceder a un resumen final del desempeño del usuario.

A diferencia de nuestra propuesta anterior, decidimos eliminar el buzzer y generar la retroalimentación auditiva directamente desde el computador. Para ello, el software permite acceder a archivos de audio y reproducir fragmentos musicales asociados a las presiones correctas.

## 5. Componentes principales

| Componente | Cantidad |
|---|---:|
| Sensores de fuerza FSR | 5 |
| ESP32 DevKit V1 de 38 pines | 1 |
| Luces LED | 5 |
| Resistencias de 1 kΩ | 1 |
| Resistencias de 10 kΩ | 5 |
| Resistencias de 330 kΩ | 5 |
| Placa de circuito impreso (PCB) | 1 |
| Teclas impresas en 3D | 5 |
| Carcasa impresa en 3D | 1 |
| Cable USB | 1 |
| Bombillas y palitos de madera | Según necesidad |
| Cables y conexiones eléctricas | Según necesidad |
| Computador | 1 |

## 6. Firmware

### Placa utilizada

Para el desarrollo del proyecto utilizamos una ESP32 DevKit V1, la cual permite adquirir las señales de los sensores FSR, controlar los LEDs y establecer una comunicación inalámbrica con la interfaz web.

Sus principales características y configuraciones son:

- Modelo: ESP32 DevKit V1.
- Módulo: ESP32-WROOM-32.
- Número de pines: 38.
- Resolución del ADC: 12 bits.
- Velocidad de comunicación serial: 115200 baudios.
- Comunicación inalámbrica: Wi-Fi.
- Alimentación: conexión USB.

### Herramientas de programación

Para compilar y cargar el firmware se recomienda utilizar Arduino IDE junto con el paquete de placas ESP32 desarrollado por Espressif Systems.

### Bibliotecas y dependencias

Para el funcionamiento del código se utilizaron dos bibliotecas principales:

- `WiFi.h`: permite conectar la ESP32 a una red Wi-Fi local.
- `WebServer.h`: permite implementar un servidor web dentro de la ESP32 y establecer la comunicación con el navegador.

Ambas bibliotecas se encuentran incluidas en el paquete de desarrollo de ESP32 para Arduino, por lo que no requieren una instalación independiente.

### Configuración de pines

La distribución de los pines utilizados en la versión actual del firmware es la siguiente:

| Tecla | Sensor FSR | LED |
|---|---|---|
| Tecla 1 | GPIO 35 | GPIO 25 |
| Tecla 2 | GPIO 34 | GPIO 26 |
| Tecla 3 | GPIO 33 | GPIO 27 |
| Tecla 4 | GPIO 32 | GPIO 14 |
| Tecla 5 | GPIO 39 | GPIO 13 |

Los sensores FSR se encuentran conectados a las entradas analógicas del microcontrolador, mientras que los LEDs se encuentran conectados a sus salidas digitales.

### Parámetros de configuración

| Parámetro | Valor |
|---|---|
| Número de teclas | 5 |
| Resolución del ADC | 12 bits |
| Umbral de activación | 60 unidades ADC sobre la línea base |
| Rondas por sesión | 20 |
| Pausa entre rondas | 600 ms |
| Tiempo máximo de espera para soltar la tecla | 5000 ms |
| Muestras para calcular la línea base | 50 por sensor |
| Muestras por lectura | 4 |
| Duración de cada fragmento musical | 1,5 segundos |

### Procesamiento de las señales

Al encender el dispositivo, la ESP32 realiza una puesta a cero inicial de los sensores, calculando una línea base independiente para cada uno. Durante este proceso es importante que las teclas no estén siendo presionadas.

Posteriormente, durante las rondas, se realiza un promedio de cuatro lecturas analógicas por sensor y se resta el valor correspondiente a su línea base.

Cuando el valor obtenido supera el umbral establecido, el sistema detecta una activación. Al mismo tiempo, se registran las posibles activaciones de las teclas que no corresponden a la tecla objetivo.

Cabe mencionar que, en esta versión del prototipo, los valores registrados corresponden a unidades relativas del ADC, las cuales permiten distinguir diferentes intensidades de fuerza, pero todavía no corresponden a mediciones calibradas en Newton.

### Configuración de la red Wi-Fi

Antes de cargar el firmware, es necesario modificar las variables `WIFI_SSID` y `WIFI_PASSWORD` dentro del archivo `FingerPressWeb.ino`, incorporando el nombre y la contraseña de la red que se utilizará.

Por motivos de seguridad, se recomienda no publicar las credenciales personales de la red Wi-Fi en el repositorio.

### Compilación y carga del firmware

1. Descargar e instalar Arduino IDE.
2. Instalar el paquete de placas ESP32 de Espressif Systems mediante el gestor de placas.
3. Descargar el archivo `FingerPressWeb.ino` desde el repositorio.
4. Abrir el archivo en Arduino IDE.
5. Configurar las credenciales de la red Wi-Fi.
6. Conectar la ESP32 al computador mediante un cable USB.
7. Seleccionar la placa compatible, por ejemplo, ESP32 Dev Module.
8. Seleccionar el puerto de comunicación correspondiente.
9. Compilar el código y verificar que no existan errores.
10. Cargar el programa en la ESP32.
11. Abrir el monitor serial a 115200 baudios.
12. Identificar la dirección IP asignada al microcontrolador.

## 7. Software

### Herramientas y lenguajes utilizados

Para el desarrollo del firmware y la interfaz web se utilizaron los siguientes lenguajes:

- **HTML:** estructura y contenido de la interfaz web.
- **CSS:** diseño y organización visual de la página.
- **JavaScript:** interacción con el usuario, recepción de datos, reproducción de audio y visualización de resultados.
- **C++:** programación del firmware y del servidor web de la ESP32.

### Dependencias

La interfaz web se encuentra incorporada directamente en el firmware, por lo que no es necesario instalar un software independiente para su funcionamiento básico.

Para utilizar el sistema se requiere:

- Un navegador web.
- Una conexión a la misma red Wi-Fi que la ESP32.
- Archivos de audio en formato MP3.
- Opcionalmente, Python 3 para utilizar una biblioteca musical alojada en un servidor local.

### Comunicación entre el firmware y el software

La ESP32 funciona como un servidor web mediante el puerto HTTP 80, permitiendo acceder a la interfaz desde el navegador del computador.

La página web realiza solicitudes HTTP para obtener la información generada por el microcontrolador durante las rondas.

| Ruta | Función |
|---|---|
| `/` | Carga la interfaz web principal. |
| `/estado` | Consulta los eventos de presiones correctas. |
| `/historial` | Obtiene los resultados registrados durante las rondas. |
| `/reiniciar` | Reinicia los datos para comenzar una nueva sesión. |

Los datos se transmiten en formato JSON, permitiendo que sean procesados y visualizados mediante JavaScript.

### Configuración de los archivos musicales

El software permite utilizar dos modalidades de reproducción de audio.

**Modalidad 1: carga manual de archivos MP3**

El usuario puede seleccionar directamente un archivo musical almacenado en su computador mediante la interfaz web. Esta modalidad no requiere configurar un servidor musical adicional.

**Modalidad 2: biblioteca musical**

El usuario también puede seleccionar una canción desde la biblioteca musical incorporada en la interfaz.

Para utilizar esta modalidad, los archivos MP3 deben encontrarse disponibles en un servidor accesible desde la red local.

Una forma de iniciar este servidor consiste en abrir una terminal dentro de la carpeta que contiene los archivos musicales y ejecutar el siguiente comando:

`python -m http.server 8000`

Posteriormente, se debe modificar la variable `BIBLIOTECA_MUSICA` dentro del código, incorporando la dirección IP del computador que contiene los archivos musicales.

Los nombres de los archivos deben coincidir con los establecidos en la interfaz web.

### Ejecución del software

1. Encender la ESP32 con el firmware previamente cargado.
2. Conectar el computador a la misma red Wi-Fi que la ESP32.
3. Obtener la dirección IP del microcontrolador mediante el monitor serial.
4. Introducir la dirección IP en el navegador web.
5. Acceder a la interfaz de Finger-Press.
6. Seleccionar una canción de la biblioteca o cargar un archivo MP3.
7. Presionar el botón «Continuar».
8. Presionar el botón «Activar sonido».
9. Realizar las rondas de rehabilitación.

No es necesario ejecutar un comando adicional para iniciar la interfaz web, ya que el servidor se ejecuta automáticamente al encender la ESP32.

## 8. Forma de uso del dispositivo

**I. Conexión del dispositivo:** conectar Finger-Press al computador e iniciar la interfaz web.

**II. Inicio de la terapia:** iniciar las rondas de rehabilitación.

**III. Estimulación visual:** presionar la tecla indicada por el LED.

**IV. Retroalimentación auditiva:** escuchar el fragmento musical reproducido desde el computador como respuesta a una presión correcta.

**V. Registro de fuerza:** medir y registrar la fuerza ejercida por cada dedo mediante los sensores FSR.

**VI. Evaluación del desempeño:** visualizar los resultados del desempeño durante la sesión en la interfaz web.

### Resultados entregados al usuario

- Número de rondas completadas.
- Intensidad máxima de fuerza registrada por ronda.
- Promedio de los valores máximos registrados.
- Tiempo de reacción por ronda.
- Tiempo de reacción promedio.
- Identificación de posibles activaciones involuntarias.
- Número total de activaciones involuntarias detectadas.

## 9. Limitaciones del prototipo

A lo largo del desarrollo del proyecto nos encontramos con distintas dificultades que nos llevaron a modificar algunas de nuestras ideas iniciales. Si bien logramos integrar los principales componentes del dispositivo, todavía existen aspectos que podrían mejorarse en futuras versiones.

- **Mecanismo de las teclas:** debido a la ausencia de un mecanismo tipo clicker, tuvimos que utilizar bombillas y palitos de madera para generar un pivote que permitiera transmitir la fuerza hacia los sensores FSR.
- **Durabilidad de los materiales:** los materiales utilizados en el mecanismo de las teclas podrían deteriorarse con el uso prolongado.
- **Precisión de las mediciones:** no contamos con masas de referencia para validar experimentalmente la exactitud de las mediciones en Newton.
- **Variabilidad de los sensores:** las mediciones pueden verse afectadas por la posición y distribución de la presión ejercida sobre cada sensor.
- **Conectividad:** el funcionamiento de la interfaz web depende de una conexión Wi-Fi local.
- **Dependencia de un computador:** el dispositivo requiere un computador para visualizar los resultados y reproducir los estímulos sonoros.
- **Almacenamiento de datos:** los resultados se almacenan temporalmente en la memoria de la ESP32 y se eliminan al reiniciar la sesión o apagar el dispositivo.
- **Ergonomía:** las dimensiones de las teclas podrían no adaptarse completamente a todos los tamaños de mano.
- **Validación clínica:** todavía es necesario evaluar el funcionamiento del dispositivo en pacientes post-ACV para determinar su utilidad como herramienta de apoyo a la rehabilitación.

## 10. Conclusión

A lo largo de este proyecto logramos desarrollar un prototipo electrónico orientado a complementar las herramientas de evaluación y rehabilitación funcional de la mano en pacientes post-ACV.

Si bien nuestra propuesta fue cambiando durante el proceso, siempre mantuvimos nuestro objetivo principal: desarrollar un dispositivo que permitiera evaluar de manera independiente la fuerza ejercida por cada dedo, incorporando una experiencia de rehabilitación más dinámica e interactiva.

Además del enfoque biomédico, este proyecto nos permitió adquirir conocimientos prácticos sobre el diseño y fabricación de placas electrónicas, la programación de microcontroladores, la modelación e impresión 3D y la integración de los distintos componentes de un sistema electrónico.

Finalmente, consideramos que Finger-Press constituye una primera aproximación hacia una herramienta de apoyo a la rehabilitación, que podrá seguir desarrollándose y mejorándose mediante futuras modificaciones y pruebas de validación.
