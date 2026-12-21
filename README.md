# Sistemas Informáticos Industriales

# 🎾 JUEGO DE TENIS BÁSICO
#   Básico

Un sencillo juego de tenis (Pong clásico) desarrollado para practicar los fundamentos de la programación de videojuegos, manejo de eventos de teclado y animaciones básicas.  
Cuenta con **dos raquetas** y una **pelota** que rebota, controladas por dos jugadores.

---

## 🕹️ Cómo jugar

- **Jugador 1**
  - 🔼 `W` → Mover la raqueta hacia arriba  
  - 🔽 `S` → Mover la raqueta hacia abajo

- **Jugador 2**
  - 🔼 `O` → Mover la raqueta hacia arriba  
  - 🔽 `L` → Mover la raqueta hacia abajo

El objetivo es evitar que la pelota pase tu raqueta.  
Cada vez que un jugador falla, el oponente gana un punto.
Hay distintas versiones en las que puedes jugar contra un bot, jugar un solo cliente o varios a la vez.

---

## 🚀 Ejecución del juego según las prácticas

1. Se crean las funciones esfera mueve y raqueta mueve. Se actualiza todo el repositorio y se hace el git add, git commit, git push, git tag y git push origin.


2. Se crea una rama en Git para la practica 2. Además añadimos un proceso nuevo llamado logger (logger.cpp) que recibe datos del juego tenis por una tubería FIFO e imprime un mensaje cada vez que un jugador marca un punto. Añadimos también una función en Mundo.cpp (en OnTimer) mediante la cual cuando un jugador llega a 3 puntos, el juego tenis termina. Al terminar, el núcleo cierra sus descriptores, el read del logger devuelve 0 y el logger sale del bucle, cierra y borra el FIFO. También en CMakeLists.txt añadimos el ejecutable de logger.


3. Se ha implementado la comunicación entre el simulador del juego tenis y un proceso externo (Bot) utilizando memoria compartida POSIX ('mmap'). Se ha definido la clase que almacena los datos de esfera y raqueta1 para el bot en una estructura de datos compartida ('Datosmemcompartida.h'). Para la modificación del simulador (Mundo.h y Mundo.cpp) se ha procedido a:
- Creación y proyección en memoria del fichero compartido '\tmp\datosBot' mediante open, ftruncate y mmap (con MAP_SHARED) en Mundo::Init().
- Actualización periódica de las posiciones actuales de la esfera y la rqueta1 en memoria compartida, lectura de la accion escrito por bot y simulación de pulsación de teclas (OnKeyboardDown con 'w'y 's') en Mundo::OnTimer().
- En el destructor la liberación de la proyección en memoria con munmap.
En el programa Bot (src/bot.cpp) se ha hecho la apertura del archivo existente (\tmp\datosBot) y la proyección en memoria compartida (mmap). Además se ha implementado un bucle continuo con sondeo cada 25ms que compara la coordenada y del centro de la esfera con la de la raqueta1 para actualizar accion. Por último, se ha incluído el ejecutable de bot (bot src/bot.cpp) en el CMakeLists.txt.


4. Se ha dividido la aplicación en una arquitectura cliente-servidor mediante comunicación entre procesos utilizando tuberías con nombre (FIFO) y programación multihilo (pthread). Se han separado las clases originales (Mundo.h y Mundo.cpp) en MundoServidor y MundoCliente, generando los nuevos ejecutables servidor (src/servidor.cpp) y cliente (src/cliente.cpp) en el CMakeLists.txt. Se ha hecho de la siguiente forma:
- Creación de dos tuberías con nombre (fifo_estado y fifo_teclas) mediante mkfifo en MundoServidor y apertura de sus extremos de lectura y escritura (open) en Init() siguiendo el orden correspondiente para evitar interbloqueos.
- Envío periódico del estado del mundo desde el servidor hacia el cliente a través de fifo_estado (write) y recepción en MundoCliente (read) para su representación gráfica, manteniendo la comunicación con logger y bot.
- Creación de un hilo secundario en MundoServidor::Init() mediante pthread_create encargado de leer de forma concurrente las acciones enviadas por el cliente a través de fifo_teclas (read), mientras el hilo principal actualiza la lógica en OnTimer().
- Cierre de los descriptores de archivo (close) y eliminación de los ficheros FIFO del sistema (unlink) en los destructores correspondientes al finalizar la ejecución.


5. Se ha sustituido la comunicación entre servidor y cliente mediante tuberías con nombre por comunicación en red utilizando sockets (Socket.h y Socket.cpp incluidos en el CMakeLists.txt), ampliando posteriormente el servidor a una arquitectura concurrente multijugador. Se ha realizado todo de la siguiente forma:

- Inicialización del socket servidor en MundoServidor (InitServer y Accept) y conexión desde MundoCliente (Connect), enviando el nombre del jugador al establecer la conexión y manteniendo la comunicación con logger mediante FIFO y con bot mediante memoria compartida.
- Sustitución de las operaciones de lectura y escritura en tuberías por envío y recepción a través de sockets (Send y Receive) para transmitir periódicamente el estado del juego desde el servidor y las teclas pulsadas desde cada cliente.
- Implementación de soporte concurrente para múltiples clientes mediante vectores dinámicos (std::vector<Socket> conexiones y std::vector<std::string> nombres), lanzando un hilo principal (GestionaConexiones) para aceptar nuevos jugadores sin bloquear la partida.
- Creación de un hilo independiente por cada cliente conectado (RecibeComandosJugador) encargado de procesar las acciones de su raqueta asignada (jugador 1 o jugador 2) mientras el servidor difunde el estado actualizado a todos los clientes en OnTimer().



*/(SIEMPRE EJECUTAR LOGGER->SERVIDOR->CLIENTE->BOT)/*



   
