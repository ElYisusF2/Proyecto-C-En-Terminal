#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAXCHAR 80

//Distingue el Sistema Operativo
#ifdef _WIN32
  #define CLEAR "cls"
#else
  #define CLEAR "clear"
#endif

//Definir tipos de datos
typedef struct {
  char nombre[MAXCHAR];
  int edad;
  char correo[MAXCHAR];
} Cliente;

typedef struct {
  int ID;
  char nombre[MAXCHAR];
  int anho;
  char clasificacion; //A, B, C, D
} Peli;

typedef struct {
  int dia;
  int mes;
  int anho;
} Fecha;

typedef struct {
  char nombreCliente[MAXCHAR];
  char nombrePeli[MAXCHAR];
  Fecha fecha; //Con formato
  int calificacion; //max 5
} YaVista;

//Prototipo de funciones
void Menu(void);

void nuevoCliente(Cliente **arreglo, int *tamanho);
void nuevaPeli(Peli **peliculas, int *numPelis, int *nuevoID);
void nuevaPeliVista(YaVista **pelisVistas, int *numYaVistas, Cliente *clientes, int numClientes, Peli *peliculas, int numPelis);

void modificarCliente(Cliente *clientes, int numClientes);
void modificarPelicula(Peli *peliculas, int numPelis);

void eliminarCliente(Cliente **clientes, int *numClientes);
void eliminarPelicula(Peli **peliculas, int *numPelis);

void binarioClientes(Cliente *clientes, int numClientes);
void binarioPeliculas(Peli *peliculas, int numPelis);
void binarioYaVistas(YaVista *pelisVistas, int numYaVistas);

void buscarCliente(Cliente *clientes, int numClientes);
void buscarPeli(Peli *peliculas, int numPelis);
void buscarCalif(YaVista *pelisVistas, int numYaVistas);
void listarPelis(YaVista *pelisVistas, int numYaVistas);

void actualizarYaVistas(YaVista **pelisVistas, Cliente *clientes, Peli *peliculas, int *numYaVistas, int numClientes, int numPelis);

// ------------------------- Funcion Principal ----------------------------
int main(void) {
  system(CLEAR); //Limpiar terminal

  //Creo variables de los datos iniciando arrays dinámicos y contadores en 0s
  Cliente *clientes = NULL;
  int numClientes = 0;

  Peli *peliculas = NULL;
  int numPelis = 0;
  int nuevoID = 1;

  YaVista *pelisVistas = NULL;
  int numYaVistas = 0;

  //Elección desde el menú para elegir qué acción realizar
  int opciones = 0;
  while(opciones != 15){ 
    Menu();
    scanf("%i", &opciones);
    switch(opciones){
      case 1: //Ingresar Cliente
        nuevoCliente(&clientes, &numClientes);
        break;
      case 2: //Ingresar Peli
        nuevaPeli(&peliculas, &numPelis, &nuevoID);
        break;
      case 3: //Ingresar YaVista
        nuevaPeliVista(&pelisVistas, &numYaVistas, clientes, numClientes, peliculas, numPelis);
        break;
      case 4: //Modificar Clientes
        modificarCliente(clientes, numClientes);
        break;
      case 5: //Modificar Pelis
        modificarPelicula(peliculas, numPelis);
        break;
      case 6: //Eliminar Clientes
        eliminarCliente(&clientes, &numClientes);
        actualizarYaVistas(&pelisVistas, clientes, peliculas, &numYaVistas, numClientes, numPelis);
        break;
      case 7: //Eliminar Pelis
        eliminarPelicula(&peliculas, &numPelis);
        actualizarYaVistas(&pelisVistas, clientes, peliculas, &numYaVistas, numClientes, numPelis);
        break;
      case 8: //Guardar Clientes en archivos binarios
        binarioClientes(clientes, numClientes);
        break;
      case 9: //Guardar Películas en archivos binarios
        binarioPeliculas(peliculas, numPelis);
        break;
      case 10: //Guardar YaVistas en archivos binarios
        binarioYaVistas(pelisVistas, numYaVistas);
        break;
      case 11: //Busca Cliente por correo
        buscarCliente(clientes, numClientes);
        break;
      case 12: //Buscar Película por ID
        buscarPeli(peliculas, numPelis);
        break;
      case 13: //Buscar Película por Calificación
        buscarCalif(pelisVistas, numYaVistas);
        break;
      case 14: //Buscar listado de clientes por Película Vista
        listarPelis(pelisVistas, numYaVistas);
        break;
      case 15: //Finalizar programa
        system(CLEAR);
        printf("\n%22c¡Hasta luego!\n\n", 32); //13 espacios+
        //Libero espacios de memoria al terminar la ejecución
        free(clientes);
        free(peliculas);
        free(pelisVistas);
        exit(0);
      default:
        system(CLEAR);
        fflush(stdin); //Limpiar el lector de entrada
        printf("\nOpción inválida, intente de nuevo: \n\n");
    }
  }
}
// ------------------------- Fin de función principal ---------------------


//Función para mostrar menú
void Menu(void){
  printf("   ------------------------------------------------------- \n");
  printf("  |         Bienvenido a <Streaming Company>              |\n");
  printf("  |                                                       |\n");
  printf("  |   1 - Ingresar información de nuevo cliente......     |\n");
  printf("  |   2 - Ingresar información de nueva película.....     |\n");
  printf("  |   3 - Ingresar nueva película vista por cliente..     |\n");
  printf("  |   4 - Modificar información de cliente...........     |\n");
  printf("  |   5 - Modificar información de películas.........     |\n");
  printf("  |   6 - Eliminar cliente...........................     |\n");
  printf("  |   7 - Eliminar película..........................     |\n");
  printf("  |   8 - Guardar clientes en binarios...............     |\n");
  printf("  |   9 - Guardar peliculas en binarios..............     |\n");
  printf("  |  10 - Guardar visualizaciones en binarios........     |\n");
  printf("  |  11 - Buscar cliente por correo..................     |\n");
  printf("  |  12 - Buscar película por ID.....................     |\n");
  printf("  |  13 - Buscar película por calificación...........     |\n");
  printf("  |  14 - Listado de películas vista por cliente.....     |\n");
  printf("  |  15 - Salir......................................     |\n");
  printf("  |                                                       |\n");
  printf("  |_______________________________________________________|\n\n");
  printf("Indique la operación a realizar: ");
}

// ----------------------- Añadir clientes --------------------------------
void nuevoCliente(Cliente **clientes, int *numClientes){
  system(CLEAR);
  //Aumenta el tamaño del arreglo clientes con memoria dinámica
  (*numClientes)++;
  *clientes = realloc(*clientes, (*numClientes) * sizeof(Cliente));
  if(*clientes == NULL){
    printf("\nError al asignar la memoria\n");
    exit(1);
  }

  Cliente nuevoCliente;
  
  printf("Ingrese el nombre del cliente: ");
  scanf(" %[^\n]", nuevoCliente.nombre);

  printf("Ingrese la edad del cliente: ");
  scanf("%d", &nuevoCliente.edad);

  printf("Ingrese un correo único para el cliente: ");
  scanf(" %[^\n]", nuevoCliente.correo);

  //Verificar que el correo sea único
  for (int i = 0; i < *numClientes - 1; i++) {
    if (strcmp(nuevoCliente.correo, (*clientes)[i].correo) == 0) {
      system(CLEAR);
      printf("\nError: el correo ya existe para otro cliente. Intente de nuevo.\n");
      printf("--------------------------------------------------------\n\n");

      (*numClientes)--;
      return;
    }
  }

  //Agrega el nuevo elemento al arreglo
  (*clientes)[(*numClientes) - 1] = nuevoCliente;
  system(CLEAR);
  printf("\n                ¡Cliente añadido!\n");
  printf("------------------------------------------------------------\n\n");
}

// ----------------------- Añadir películas -------------------------------
void nuevaPeli(Peli **peliculas, int *numPelis, int *nuevoID){
  system(CLEAR);
  //Aumenta el tamaño del arreglo de pelis con memoria dinámica
  (*numPelis)++;
  *peliculas = realloc(*peliculas, (*numPelis) * sizeof(Peli));
  if(*peliculas == NULL){
    printf("\nError al asignar la memoria\n");
    exit(1);
  }

  Peli nuevaPelicula;
  
  printf("Ingrese el nombre de la película: ");
  scanf(" %[^\n]", nuevaPelicula.nombre);

  printf("Ingrese la clasificación de la película (A, B, C o D): ");
  scanf(" %c", &nuevaPelicula.clasificacion);

  printf("Ingrese el año de lanzamiento de la película: ");
  scanf("%d", &nuevaPelicula.anho);

  //Asigno el ID con un contador que va avanzando con cada ingreso de dato
  nuevaPelicula.ID = *nuevoID;
  (*nuevoID)++;

  //Agrega el nuevo elemento al arreglo
  (*peliculas)[(*numPelis) - 1] = nuevaPelicula;
  system(CLEAR);
  printf("\n                ¡Pelicula añadida!\n");
  printf("------------------------------------------------------------\n\n");
}

// --------------------- Añadir peli ya vista -----------------------------
void nuevaPeliVista(YaVista **pelisVistas, int *numYaVistas, Cliente *clientes, int numClientes, Peli *peliculas, int numPelis){
  system(CLEAR);
  //Condiciones para verificar que existan clientes y películas
  if(numClientes == 0){
    printf("Aún no hay clientes registrados...\n\n");
    return;
  }

  if(numPelis == 0){
    printf("Aún no hay películas registradas...\n\n");
    return;
  }
  
  //Aumenta el tamaño del arreglo de ya vistas con memoria dinámica
  (*numYaVistas)++;
  *pelisVistas = realloc(*pelisVistas, (*numYaVistas) * sizeof(YaVista));
  if(*pelisVistas == NULL){
    printf("\nError al asignar la memoria\n");
    exit(1);
  }

  YaVista nuevaPeliVista;
  Fecha nuevaFecha;

  int opcionC = 0, opcionP = 0;

  //Elección de Cliente
  for(int i = 0; i < numClientes; i++){
    printf("|    %d - %s\n", i + 1, clientes[i].nombre);
  }
  while(opcionC < 1 || opcionC > numClientes){
    printf("|  Indique al cliente que vió la película: ");
    scanf("%d", &opcionC); 
  }
  strcpy(nuevaPeliVista.nombreCliente, clientes[opcionC - 1].nombre);

  //Elección de Película
  for(int j = 0; j < numPelis; j++){
    printf("|    %d - %s\n", j + 1, peliculas[j].nombre);
  } 
  while(opcionP < 1 || opcionP > numPelis){
    printf("|  Indique la película vista: ");
    scanf("%d", &opcionP); 
  }
  strcpy(nuevaPeliVista.nombrePeli, peliculas[opcionP - 1].nombre);

  printf("Ingrese la fecha en la que se vio (dd/mm/yyyy): ");
  scanf("%d/%d/%d", &nuevaFecha.dia, &nuevaFecha.mes, &nuevaFecha.anho);
  nuevaPeliVista.fecha = nuevaFecha;

  nuevaPeliVista.calificacion = -1;
  while(nuevaPeliVista.calificacion < 0 || nuevaPeliVista.calificacion > 5){
    printf("Ingrese la calificación (0-5): ");
    scanf("%d", &nuevaPeliVista.calificacion);
  }

  //Agrega el nuevo elemento al arreglo
  (*pelisVistas)[(*numYaVistas) - 1] = nuevaPeliVista;
  system(CLEAR);
  printf("\n              ¡Pelicula ya vista añadida!\n");
  printf("------------------------------------------------------------\n\n");
}

// --------------------- Modificar Clientes ------------------------
void modificarCliente(Cliente *clientes, int numClientes){
  system(CLEAR);
  
  if(numClientes == 0){
    printf("No hay clientes registrados...\n\n");
    return;
  }

  //Busqueda de correo para ubicar el indice del cliente
  char correo[MAXCHAR];
  printf("Ingrese el correo del cliente a modificar: ");
  scanf(" %[^\n]", correo);

  int indice = -1; //Inicio en -1 porque indice va de 0 hasta n

  for(int i = 0; i < numClientes; i++){
    if(strcmp(correo, clientes[i].correo) == 0){
      indice = i; //Si encuentra el correo, toma el indice
      break;
    }
  }

  if(indice == -1){
    printf("No se encontró ningún cliente con ese correo\n");
    return;
  }

  int opcion = 0;
  while(opcion != 4){
  printf("|---------------------------------|\n");
  printf("|  ¿Qué dato desearía cambiar?    |\n");
  printf("|     1 - Nombre................  |\n");
  printf("|     2 - Edad..................  |\n");
  printf("|     3 - Correo................  |\n");
  printf("|     4 - Salir.................  |\n");
  printf("|---------------------------------|\n");
  printf("Elegir: ");
  scanf("%d", &opcion);

    //Opciones para modificar al cliente
    switch(opcion){
      case 1:
        printf("Ingrese el nuevo nombre del cliente: ");
        scanf(" %[^\n]", clientes[indice].nombre);
        break;
      case 2:
        printf("Ingrese la nueva edad del cliente: ");
        scanf("%d", &clientes[indice].edad);
        break;
      case 3:
        printf("Ingrese el nuevo correo del cliente: ");
        scanf(" %[^\n]", clientes[indice].correo);
        break;
      case 4:
        system(CLEAR);
        printf("            ¡Cliente modificado!\n");
        printf("----------------------------------------------------\n\n");
        return;
      default:
        system(CLEAR);
        fflush(stdin);
        printf("Opción inválida, intente de nuevo: ");
    }
  }
}

// --------------------- Modificar Peliculas ------------------------
void modificarPelicula(Peli *peliculas, int numPelis){
  system(CLEAR);
  
  if(numPelis == 0){
    printf("No hay películas registradas...\n\n");
    return;
  }

  //Busqueda del nombre para ubicar el indice de la película
  char nombre[MAXCHAR];
  system(CLEAR);
  printf("Ingrese el nombre de la película a modificar: ");
  scanf(" %[^\n]", nombre);

  int indice = -1; //Inicio en -1 porque indice va de 0 hasta n

  for(int i = 0; i < numPelis; i++){
    if(strcmp(nombre, peliculas[i].nombre) == 0){
      indice = i; //Si encuentra el correo, toma el indice
      break;
    }
  }

  if(indice == -1){
    printf("No se encontró ningún cliente con ese correo\n");
    return;
  }

  int opcion = 0;
  while(opcion != 4){
  printf("|---------------------------------|\n");
  printf("|  ¿Qué dato desearía cambiar?    |\n");
  printf("|     1 - Nombre................  |\n");
  printf("|     2 - Año de estreno........  |\n");
  printf("|     3 - Clasificación.........  |\n");
  printf("|     4 - Salir.................  |\n");
  printf("|---------------------------------|\n");
  printf("Elegir: ");
  scanf("%d", &opcion);

    //Opciones para modificar al cliente
    switch(opcion){
      case 1:
        printf("Ingrese el nombre de la película modificada: ");
        scanf(" %[^\n]", peliculas[indice].nombre);
        break;
      case 2:
        printf("Ingrese el año de lanzamiento modificado: ");
        scanf("%d", &peliculas[indice].anho);
        break;
      case 3:
        printf("Ingrese la clasificación modificada: ");
        scanf(" %c", &peliculas[indice].clasificacion);
        break;
      case 4:
        system(CLEAR);
        printf("            ¡Pelicula modificada!\n");
        printf("----------------------------------------------------\n\n");
        return;
      default:
        system(CLEAR);
        fflush(stdin);
        printf("Opción inválida, intente de nuevo: ");
    }
  }
}

// --------------------- Eliminar Clientes ------------------------
void eliminarCliente(Cliente **clientes, int *numClientes){
  system(CLEAR);
  if(*numClientes == 0){
    printf("No hay clientes registrados...\n\n");
    return;
  }

  //Busqueda de correo para ubicar el indice del cliente
  char correo[MAXCHAR];
  system(CLEAR);
  printf("Ingrese el correo del cliente a eliminar: ");
  scanf(" %[^\n]", correo);

  int indice = -1; //Inicio en -1 porque indice va de 0 hasta n

  for(int i = 0; i < *numClientes; i++){
    if(strcmp(correo, (*clientes)[i].correo) == 0){
      indice = i; //Si encuentra el correo, toma el indice
      break;
    }
  }

  if(indice == -1){
    printf("No se encontró el correo...");
    return;
  }

  //Ciclo que elimina el elemento al hacer que todos recorran una posición
  for(int i = indice; i < *numClientes; i++){
    (*clientes)[i] = (*clientes)[i + 1];
  }

  //Reduzco el número de clientes
  (*numClientes)--;

  //Recalculo la memoria para el arreglo
  *clientes = realloc(*clientes, (*numClientes) * sizeof(Cliente));

  printf("              ¡Cliente eliminado!\n");
}

// --------------------- Eliminar Peliculas ------------------------
void eliminarPelicula(Peli **peliculas, int *numPelis){
  system(CLEAR);
  if(*numPelis == 0){
    printf("No hay películas registrados...\n\n");
    return;
  }

  //Busqueda de correo para ubicar el indice de la película
  char nombre[MAXCHAR];
  system(CLEAR);
  printf("Ingrese el nombre de la película a eliminar: ");
  scanf(" %[^\n]", nombre);

  int indice = -1; //Inicio en -1 porque indice va de 0 hasta n

  for(int i = 0; i < *numPelis; i++){
    if(strcmp(nombre, (*peliculas)[i].nombre) == 0){
      indice = i; //Si encuentra el nombre, toma el indice
      break;
    }
  }

  if(indice == -1){
    printf("No se encontró la película...");
    return;
  }

  //Ciclo que elimina el elemento al hacer que todos recorran una posición
  for(int i = indice; i < *numPelis; i++){
    (*peliculas)[i] = (*peliculas)[i + 1];
  }

  //Reduzco el número de películas
  (*numPelis)--;

  //Recalculo la memoria para el arreglo
  *peliculas = realloc(*peliculas, (*numPelis) * sizeof(Cliente));

  printf("              ¡Película eliminada!\n");
}

// ------------------ Guardar Clientes en Binario ------------------------
void binarioClientes(Cliente *clientes, int numClientes){
  system(CLEAR);

  if(numClientes == 0){
    printf("Aún no hay clientes que guardar...\n\n");
    return;
  }
  
  FILE *fpc = fopen("clientes.bin", "ab"); //Abre archivo de clientes
  if(fpc == NULL){
    perror("Error al crear/abrir el archivo deseado\n");
  } else {
    fwrite(clientes, sizeof(Cliente), numClientes, fpc);
  }
  fclose(fpc); //Cierra el archivo

  printf("\n        ¡Clientes almacenados en Archivos Binarios!\n");
  printf("------------------------------------------------------------\n\n");
}

// ------------------ Guardar Películas en Binario ------------------------
void binarioPeliculas(Peli *peliculas, int numPelis){
  system(CLEAR);
  
  if(numPelis == 0){
    printf("Aún no hay películas que guardar...\n\n");
    return;
  }
  
  FILE *fpp = fopen("peliculas.bin", "ab"); //Abre archivo de películas
  if(fpp == NULL){
    perror("Error al crear/abrir el archivo deseado\n");
  } else {
    fwrite(peliculas, sizeof(Peli), numPelis, fpp);
  }
  fclose(fpp); //Cierra el archivo

  printf("\n        ¡Películas almacenadas en Archivo Binario!\n");
  printf("------------------------------------------------------------\n\n");
}

// ------------------ Guardar Ya Vistas en Binario ------------------------
void binarioYaVistas(YaVista *pelisVistas, int numYaVistas){
  system(CLEAR);
  
  if(numYaVistas == 0){
    printf("Aún no hay películas vistas que guardar...\n\n");
    return;
  }
  
  FILE *fpv = fopen("yavistas.bin", "ab"); //Abre archivo de Ya Vistas
  if(fpv == NULL){
    perror("Error al crear/abrir el archivo deseado\n");
  } else {
    fwrite(pelisVistas, sizeof(YaVista), numYaVistas, fpv);
  }
  fclose(fpv); //Cierra el archivo

  printf("\n     ¡Películas vistas almacenadas en Archivo Binario!\n");
  printf("------------------------------------------------------------\n\n");
}

// --------------------- Buscar cliente por correo ------------------------
void buscarCliente(Cliente *clientes, int numClientes){
  system(CLEAR);
  if(numClientes == 0){
    printf("Aún no hay clientes registrados...\n\n");
    return;
  }

  char correo[MAXCHAR];

  printf("Indique el correo del cliente a buscar: ");
  scanf(" %[^\n]", correo);

  int indice = -1; //Inicio en -1 porque indice va de 0 hasta n
  
  for(int i = 0; i < numClientes; i++){
    if(strcmp(correo, clientes[i].correo) == 0){
      indice = i;
      break;
    }
  }

  if(indice == -1){
    printf("No se encontró el correo\n");
    return;
  } else{
    system(CLEAR);
    printf("¡Cliente encontrado!\n");
    printf("  Nombre:  %s\n", clientes[indice].nombre);
    printf("  Edad:    %d\n", clientes[indice].edad);
    printf("  Correo:  %s\n", clientes[indice].correo);
  }
  printf("------------------------------------------------------------\n\n");
}

// --------------------- Buscar película por ID ------------------------
void buscarPeli(Peli *peliculas, int numPelis){
  system(CLEAR);
  if(numPelis == 0){
    printf("Aún no hay películas registradas...\n\n");
    return;
  }

  int ID;

  printf("Indique el ID de la película a buscar (del 0001 al %04d): ", numPelis);
  scanf("%d", &ID);

  int indice = -1; //Inicio en -1 porque indice va de 0 hasta n
  
  for(int i = 0; i < numPelis; i++){
    if(ID == peliculas[i].ID){
      indice = i;
      break;
    }
  }

  if(indice == -1){
    printf("No se encontró el ID de la película\n");
    return;
  } else{
    system(CLEAR);
    printf("¡Película encontrada!\n");
    printf("  Nombre:              %s\n", peliculas[indice].nombre);
    printf("  Año de Lanzamiento:  %d\n", peliculas[indice].anho);
    printf("  Clasificación:       %c\n", peliculas[indice].clasificacion);
  }
  printf("------------------------------------------------------------\n\n");
}

// ------------------ Buscar película por Calificación --------------------
void buscarCalif(YaVista *pelisVistas, int numYaVistas){
  system(CLEAR);
  if(numYaVistas == 0){
    printf("Aún no hay películas calificadas...\n\n");
    return;
  }

  int calif = -1;

  while(calif < 0 || calif > 5){
    printf("Indique la calificación a buscar (0 - 5): ");
    scanf("%d", &calif);
  }

  int indice = -1; //Inicio en -1 porque indice va de 0 hasta n

  //Para verificar que haya al menos una peli con esa calificación
  for(int i = 0; i < numYaVistas; i++){
    if(calif == pelisVistas[i].calificacion){
      indice = i;
      break;
    }
  }

  if(indice == -1){
    printf("No se encontraron películas con esa calificación\n");
    return;
  } else{
    system(CLEAR);
    printf("¡Películas encontradas!\n");
    for(int j = 0; j < numYaVistas; j++){
      if(calif == pelisVistas[j].calificacion){
        printf("Nombre de la película:          %s\n", pelisVistas[j].nombrePeli);
        printf("Calificación:                   %d\n", pelisVistas[j].calificacion);
        printf("Fecha (vista por cliente):      %d/%d/%d\n", pelisVistas[j].fecha.dia, pelisVistas[j].fecha.mes, pelisVistas[j].fecha.anho);
        printf("Cliente que la calificó así:    %s\n", pelisVistas[j].nombreCliente);
        printf("\n");
      }
    }
  }
  printf("------------------------------------------------------------\n\n");
}

// ------------------ Listar películas por cliente --------------------
void listarPelis(YaVista *pelisVistas, int numYaVistas){
  system(CLEAR);
  
  if(numYaVistas == 0){
    printf("Aún no hay películas vistas que mostrar...\n\n");
    return;
  }

  char nombre[MAXCHAR];

  printf("Ingrese el nombre para buscar las películas vistas por cliente: ");
  scanf(" %[^\n]", nombre);
  
  int indice = -1;
  
  for(int i = 0; i < numYaVistas; i++){
    if(strcmp(nombre, pelisVistas[i].nombreCliente) == 0){
      indice = i;
      break;
    }
  }

  if(indice == -1){
    printf("No se encontró el nombre ingresado...\n");
    return;
  } else{
    system(CLEAR);
    printf("¡Películas encontradas!\n");
    for(int j = 0; j < numYaVistas; j++){
      if(strcmp(nombre, pelisVistas[j].nombreCliente) == 0){
        printf("Nombre de la película:       %s\n", pelisVistas[j].nombrePeli);
        printf("Calificación:                %d\n", pelisVistas[j].calificacion);
        printf("Fecha en la que se vió:      %d/%d/%d\n", pelisVistas[j].fecha.dia, pelisVistas[j].fecha.mes, pelisVistas[j].fecha.anho);
        printf("\n");
      }
    }
  }
  printf("------------------------------------------------------------\n\n");
}


// --------------------- Actualizar Ya Vistas ------------------------
void actualizarYaVistas(YaVista **pelisVistas, Cliente *clientes, Peli *peliculas, int *numYaVistas, int numClientes, int numPelis){
  // Variables auxiliares para guardar los registros actualizados
  YaVista *nuevasPelisVistas = NULL;
  int nuevoNumYaVistas = 0;

  //¿Se eliminó cliente?
  bool clienteEliminado = false;
  for (int i = 0; i < *numYaVistas; i++) {
    bool clienteEncontrado = false;
    for (int j = 0; j < numClientes; j++) {
      if (strcmp((*pelisVistas)[i].nombreCliente, clientes[j].nombre) == 0) {
        clienteEncontrado = true;
        break;
      }
    }
    
    if (clienteEncontrado == false) {
      clienteEliminado = true;
      continue;
    }

    //¿Se eliminó película?
    bool peliculaEliminada = false;
    for (int k = 0; k < numPelis; k++) {
      if (strcmp((*pelisVistas)[i].nombrePeli, peliculas[k].nombre) == 0) {
        peliculaEliminada = true;
        break;
      }
    }

    if (peliculaEliminada == false) {
      continue;
    }

    //Actualizar los auxiliares
    nuevoNumYaVistas++;
    nuevasPelisVistas = realloc(nuevasPelisVistas, nuevoNumYaVistas * sizeof(YaVista));
    if (nuevasPelisVistas == NULL) {
        printf("\nError al asignar la memoria\n");
        exit(1);
    }
    nuevasPelisVistas[nuevoNumYaVistas - 1] = (*pelisVistas)[i];
  }

  // Libero memoria del arreglo original
  free(*pelisVistas);

  //Actualizar los arreglos originales
  *pelisVistas = nuevasPelisVistas;
  *numYaVistas = nuevoNumYaVistas;

  printf("         ¡Películas Ya Vistas actualizadas!\n");
  printf("------------------------------------------------------------\n\n");
}
