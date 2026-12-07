# Decisiones de diseño — Invasores
## 1. Contenedores y eliminación de entidades

Se utilizó `std::vector` para almacenar los enemigos y proyectiles, debido a que su cantidad cambia durante la partida. Este contenedor permite recorrer fácilmente todos los elementos y acceder a ellos mediante índices.
Para eliminar las entidades destruidas se utiliza `std::erase_if` después de gestionar las colisiones. Esto evita eliminar elementos mientras se recorren los contenedores y utilizar iteradores invalidados.
Como alternativa, se consideró `std::list`, pero se prefirió `std::vector` porque el juego realiza recorridos frecuentes de las entidades y no necesita insertar elementos en posiciones intermedias.

## 2. Concurrencia y protección de la cola

La clase `ColaDeComandos` utiliza un `std::mutex` para proteger su `std::queue<char>`. Tanto el método `agregar()` como el método `sacar()` utilizan `std::lock_guard`, garantizando que solamente un hilo pueda acceder a la cola a la vez.
Sin el candado, el hilo del teclado y el hilo principal podrían acceder y modificar la cola simultáneamente, provocando condiciones de carrera, pérdida de comandos o comportamiento indefinido.
Se descartó utilizar únicamente variables atómicas porque estas no protegen todas las operaciones que se realizan sobre la cola. Además, `std::lock_guard` permite liberar automáticamente el candado al finalizar cada operación.

## 3. Gestión de memoria y propiedad
Se utilizó `std::unique_ptr` para almacenar los enemigos y proyectiles, ya que la clase `Juego` es la única propietaria de estas entidades.
Los objetos se crean mediante `std::make_unique` y su memoria se libera automáticamente cuando son eliminados de los vectores o cuando se destruye el juego.
Se descartó `std::shared_ptr` porque no existe la necesidad de compartir la propiedad de las entidades entre diferentes objetos. También se descartaron los punteros propietarios convencionales para evitar la gestión manual de memoria y posibles fugas.
La excepción es `Grilla<T>`, que administra directamente su bloque de memoria mediante `new[]` y `delete[]`, siguiendo los requisitos del enunciado y utilizando RAII.