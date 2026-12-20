#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

int main(int argc, char **argv) {
    int fd, n;
    char buffer[1024];
    const char *ruta = "/tmp/FIFO_LOGGER";  // /tmp porque es 1 carpeta donde cualquiera puede crear archivos temp

    /* borrar FIFO por si existiera previamente */
    unlink(ruta);

    /* crear el FIFO */
    if (mkfifo(ruta, 0600) < 0) {
        perror("No puede crearse el FIFO");
        return(1);
    }
    
    fd = open(ruta, O_RDONLY);              // bloquea hasta que tenis abra
    
    /* Abrir el FIFO */
    if (fd < 0) {
        perror("No puede abrirse el FIFO");
        return(1);
    }
    
    /* Leer de la FIFO */
    while ((n = read(fd, buffer, sizeof(buffer) -1)) > 0) {
        buffer[n] = '\0';                   // read no pone el fin de cadena, bucle acaba cuando tenis cierra tubería 
        printf("%s", buffer);               // imprimir el texto en la pantalla
        fflush(stdout);
    }
    
    close(fd);                              // n == 0: tenis cerró su extremo (cierras tu acceso)
    unlink(ruta);                           // luego borras el nombre
    return(0);
}
