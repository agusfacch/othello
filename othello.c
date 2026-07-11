#include <stdio.h>
#include <stdlib.h>//para la funcion rand y srand, también para la funcion exit.
#include <stdbool.h> //de aca viene la palabra reservada true y false, hace esas devoluciones (0 o 1)
#include <unistd.h> //para getpid
#include <sys/types.h> //viene a la par de get pid
#include <string.h> //es una libreria inventada para manipular cadenas y obtener informacion de ellas (contiene strcspn, strlen, )
#include <ctype.h> //incluye la funcion isalpha, isdigit y toupper. Todas usadas en cadenas de texto
#include <time.h> //incluye time()

#define t 20 //estos son los maximos caracteres que soporta la cadena de texto para el ingreso del nombre del usuario
#define n 8 //es el numero de casilleros que hay (8x8)

void menuPrincipal();
void reglasDelJuego();
int comenzarPartida();
void estadisticaPartida();
bool soloLetras(char texto[t]);


void partidaJcj();
void ingresaJugadaJcj();
void ingresoNombresJcj();
void ingresoColoresJcj();
void sorteoinicialJcj();


void ingresoColoresJcE(); 
void ingresoNombreJcE();
void sorteoJcE();
void partidaJcE();
void nombreJcE();
void movimientosFinalesJcE();
void movimientoHumanoJcE(char colorDeTurno);
void movimientoMaquinaJcE();
int cantidadVolteosJcE(int fila, int columna, char colorDeTurno);
bool esquinaLibreJcE();
bool movimientoPeligrosoJcE(int fila, int columna);


void mostrarTablero();
void inicializaTablero();
void limpiaLosAsteriscos();


bool hayMovimientoPara(char color);
bool movimientoEsValido(int fila, int col, char colorDeTurno);
void aplicoMovimiento(int fila, int col, char colorDeTurno);
void marcarMovimientosPosibles(char colorDeTurno);
void obtenerEstadoTablero(int *contadorBlancas, int *contadorNegras);
bool coordenadaValida(char columna, int fila); 
void movimientosFinales();


char nombreJugador1[t], nombreJugador2[t], sistema[t]={"Sistema"};
char colorJugador1, colorJugador2, colorSistema;
char tablero[n][n], fichaBlanca = 'b', fichaNegra = 'N', espacioVacio = '-';
int turno;

//direcciones posibles [hacia arriba, abajo, derecha, izquierda, diag sup izq, diag sup derecha, diag inferior izquierda,diag inferior derecha]
int direccFil[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
int direccCol[8] = {0, 0, 1, -1, -1, 1, -1, 1};


int main(){
    printf("BIENVENIDOS AL JUEGO DE MESA OTHELLO/REVERSI");

	srand(time(NULL));
	
	while(1){
		nombreJugador1[0] = '\0';
		nombreJugador2[0] = '\0';
	
		menuPrincipal(); 

		int opcion;
		do{
    		printf("\n\nSeleccione -> ");
            scanf("%d", &opcion);
            	
            if(opcion < 1 || opcion > 3){
                printf("\nEl numero NO esta entre lo solicitado (1-3).\n");
                printf("Reinsertelo por aca:");
            }
            
       		switch(opcion){
            	case 1: int modo = comenzarPartida(); //se elije la modalidad, JcJ o JcE
						switch(modo){
        				case 1: partidaJcj();
        				break;
        				case 2: partidaJcE();
       					break;
   						}							
            	break;
            	case 2: reglasDelJuego(); break;
            	case 3: exit(0); 	//Termina el programa
        	}
		}while(opcion < 1 || opcion > 3);
	}
	
    return 0;
}

//<====================FUNCIONES MENÚ====================>
void menuPrincipal(){
	printf("\n\n<===> MENU PRINCIPAL <===>\n\n");
	printf("1. Comenzar partida.\n");
	printf("2. Ver reglas.\n");
	printf("3. Salir.");
}

void reglasDelJuego(){
    printf("\n\n<===> REGLAS DEL JUEGO <===>");
    printf("\n\n* Othello es un juego de estrategia para dos jugadores (Negras y Blancas) que se juega en un tablero de 8 por 8.\n");
    printf("El juego tradicionalmente comienza con cuatro discos en el centro.\n");
    printf("Debe poner un disco en el tablero, de tal manera que haya al menos una linea (horizontal, vertical, o diagonal, -\n");
    printf("- ocupada entre el nuevo disco y otro disco.\n");
    printf("Despues de poner el disco, voltea todos los discos (del oponente)que se encuentren atrapados entre -");
    printf("el nuevo y cualquier disco existente en el tablero.\n\n");

    printf("Los jugadores mueven una vez cada uno. Si un jugador no puede hacer ningun movimiento legal, pasa su turno al otro jugador.\n");
    printf("Cuando ningun jugador puede mover, la partida termina. La partida puede terminar antes de que el tablero esta completamente lleno.\n\n");

    printf("* El jugador con mas discos en el tablero al final de la partida gana.\n");
    printf("Si ambos jugadores tienen el mismo numero de discos, la partida termina en empate.");
}

int comenzarPartida(){
	printf("\n\n<===> MODO DE JUEGO <===>\n\n");
    printf("1. Partida JcJ.\n");
    printf("2. Partida contra la maquina.");

	int modo;
    do{
        printf("\n\nSeleccione -> ");
        scanf("%d", &modo);
        if(modo < 1 || modo > 2){
            printf("\nEl numero NO esta entre las opciones que se solicitaron.\n");
            printf("Reinsertelo por aca:");
        }
    }while(modo < 1 || modo > 2);

    return modo;
}
//<====================FIN DE FUNCIONES MENÚ====================>


//<====================FUNCIONES JcJ====================>
void partidaJcj(){            
    ingresoNombresJcj();
    ingresoColoresJcj();
    sorteoinicialJcj();
	inicializaTablero();
    
    printf("\n\n<===> PARTIDA JcJ <===>");

    while(1){
		char colorDeTurno = (turno==0)?colorJugador1 : colorJugador2;

		if(!hayMovimientoPara(colorDeTurno)){
			if(!hayMovimientoPara((colorDeTurno=='b')?'N':'b')){
				movimientosFinales();
				break;
			}
		printf("\n¡Sin movimientos! Pierde turno\n");
		turno = !turno;
		continue;	
    	}

    	marcarMovimientosPosibles(colorDeTurno);
    	mostrarTablero();
    	limpiaLosAsteriscos();
		ingresaJugadaJcj();
    	
        printf("\033[2J\033[H");        // limpia la pantalla (mueve el cursor)
    	turno = !turno;
    }	
}

void ingresoNombresJcj(){
    //acá se ingresaran en la memoria los nombres de los jugadores en las variables globales nombreJugador1 y nombreJugador2.
    while(getchar()!='\n') continue; 

    printf("\n\n<> Se requiere el nombre de los jugadores/as <>\n");
    printf("Se permiten maximo 20 caracteres, solo letras.\n");

    do{
        do{
            printf("\nNOMBRE DE JUGADOR 1: ");
            fgets(nombreJugador1, sizeof(nombreJugador1), stdin);
            nombreJugador1[strcspn(nombreJugador1, "\n")] = '\0';

            if(!soloLetras(nombreJugador1)){
                printf("\nRecorda que el nombre no puede llevar numeros ni otros simbolos.\n");
                printf("Reinsertelo por aca: ");
            }
        }while(!soloLetras(nombreJugador1));

        do{
            printf("\nNOMBRE DE JUGADOR 2: ");
            fgets(nombreJugador2, sizeof(nombreJugador2), stdin); 
            nombreJugador2[strcspn(nombreJugador2, "\n")] = '\0'; 

            if(!soloLetras(nombreJugador2)){
                printf("\n<> Recordá que el nombre no puede llevar numeros ni otros simbolos... \n");
                printf("<> Reinsertelo por acá:\n");
            }
        }while(!soloLetras(nombreJugador2));

        if(strcmp(nombreJugador1, nombreJugador2) == 0){
            printf("\n¡Los nombres no pueden ser iguales!\n\n");
            printf("<> Comienze de vuelta <>\n");
        }

    }while(strcmp(nombreJugador1, nombreJugador2) == 0);

    printf("\n¡Nombre del/la jugador/a 1 (%s), guardado con exito! \n", nombreJugador1);
    printf("¡Nombre del/la jugador/a 2 (%s), guardado con exito!\n\n", nombreJugador2);
}

void ingresoColoresJcj(){
    char eleccion;
    char cadena[10];
    
    //las variables de color de jugador son globales  
    printf("<> Eleccion de colores <>\n");
    printf("(N) - Fichas negras\n");
    printf("(B) - Fichas blancas\n");

    do{
        printf("\n* Jugador 1 (%s), seleccione las fichas con las que desea jugar: ", nombreJugador1);
        fgets(cadena, sizeof(cadena), stdin);
        cadena[strcspn(cadena, "\n")] = '\0';

        if(strlen(cadena) == 1 && (cadena[0] == 'N' || cadena[0] == 'n' || cadena[0] == 'B' || cadena[0]== 'b')){ 
            eleccion = cadena[0];
            break;
        }else{
            printf("\n¡Entrada invalida! Solo se debe de ingresar los caracteres N / B.\n"); 
        }
    }while(1);

    if(eleccion == 'N' || eleccion == 'n'){   //asigna los caracteres a los jugadores en la memoria de las variables globales
        colorJugador1 = 'N';
        colorJugador2 = 'b';
    }else if(eleccion == 'B' || eleccion == 'b'){
        colorJugador1 = 'b';
        colorJugador2 = 'N';
    }

    printf("\n¡JUGADOR 1 (%s), juega con fichas: %c!\n",nombreJugador1, colorJugador1);
    printf("¡JUGADOR 2 (%s), juega con fichas: %c!\n",nombreJugador2, colorJugador2);

}

void sorteoinicialJcj(){
    turno = rand()%2;	//Randomiza 0 y 1 (esta variable la hice global, 
    					//para que cada vez que se quiera cambiar de turno ya este asignado en la memoria elnumero que le corresponde a cada jugador)
    if(turno==0){
		printf("\n¡El primer turno le pertenece a %s!\n", nombreJugador1);
   	}else{
       	printf("\n¡El primer turno le pertenece a %s!\n", nombreJugador2);
    }
}

void ingresaJugadaJcj(){
	int fila;
	char columna;
	char colorDeTurno = (turno==0)?colorJugador1:colorJugador2;

    if(turno == 0){    
        printf("\nJuega %s\n", nombreJugador1);
    }else{
        printf("\nJuega: %s\n", nombreJugador2);
    }

    while(1){
        printf("<> Fila (1-8): "); 
        while(scanf("%d", &fila) != 1){
            printf("\n¡Solo se permiten números!\nIngreselo de vuelta: ");
            while(getchar() != '\n') continue;
            continue;
        }
            
        printf("\n<> Columna (A - H): ");	scanf(" %c", &columna);
        
        if(!coordenadaValida(columna, fila)){
            printf("\n¡Columna invalida, intenta de nuevo!\n");
            printf("<> Seleccione de vuelta el casillero: \n");
            continue;
        }

		// Convertir fila y columna a índices internos (0 a 7), (lenguaje array).
        int filaArray = fila - 1;
        char columnaArray = toupper(columna) - 'A';

        printf("\n¡Casillero seleccionado[%d][%c]!", filaArray + 1, columnaArray + 'A');

        if(movimientoEsValido(filaArray, columnaArray, colorDeTurno)){
            aplicoMovimiento(filaArray, columnaArray, colorDeTurno);
        	break; 
        }else{
            printf("\n¡Movimiento Invalido, no hubo captura de fichas!\n");
            printf("\n<> Volvé a intentar: \n");
        }
    }
}
//<====================FIN DE LAS FUNCIONES JcJ====================>


//<====================FUNCIONES Jce====================>
void partidaJcE(){
    printf("\n\n<===> PARTIDA JcE <===>");
    
    ingresoNombreJcE();
    ingresoColoresJcE();
    sorteoJcE();
    
	inicializaTablero(); 
    
	printf("\n<> COMIENZA LA PARTIDA.\n");    
	
    while(1){
 		char colorDeTurno = (turno==0)?colorJugador1:colorSistema;

		if(!hayMovimientoPara(colorDeTurno)){
			if(!hayMovimientoPara((colorDeTurno=='b')?'N':'b')){
				movimientosFinales();
				break;
			}
			printf("\n¡Sin movimientos! Pierde Turno.\n");
			turno = !turno;
			continue;
		}
        
    	if(turno == 0){ 
        	movimientoHumanoJcE(colorDeTurno);
    	}else{
          	movimientoMaquinaJcE();      
    	}
        
        printf("\033[2J\033[H");        // limpia la pantalla (mueve el cursor)
        turno = !turno;		
    }
}	

void ingresoNombreJcE(){
    while(getchar() != '\n') continue; 	//limpia el salto de línea que dejaron los anteriores scanf

    printf("\n\n<> Se requiere el nombre del jugador/a\n");
    printf("Maximo 20 caracteres, solo se permiten letras.\n");

    do{
        do{
            printf("\nNOMBRE DEL JUGADOR/A: ");
            fgets(nombreJugador1, sizeof(nombreJugador1), stdin);
            nombreJugador1[strcspn(nombreJugador1, "\n")] = '\0';

            if(!soloLetras(nombreJugador1)){
                printf("\n¡Recorda que el nombre no puede llevar numeros ni otros simbolos!\n");
                printf("Reinsertelo por aca:\n");
            }
        }while(!soloLetras(nombreJugador1));

        if(strcmp(nombreJugador1, sistema) == 0){
            printf("\n¡Los nombres no pueden ser iguales!\n");
            printf("Ingreselo de vuelta.\n");
        }

    }while(strcmp(nombreJugador1, sistema) == 0); 
    printf("\n¡Nombre de el/la jugador/a 1 (%s), guardado con exito! \n", nombreJugador1);
}

void ingresoColoresJcE(){
    char eleccion;
    char cadena[10];

    printf("\n<> Eleccion de colores\n");
    printf("(N) - Fichas negras\n");
    printf("(B) - Fichas blancas\n");

   	while(1){
		printf("\nJugador %s, seleccione las fichas con las que desea jugar: ", nombreJugador1);
        fgets(cadena, sizeof(cadena), stdin);
        cadena[strcspn(cadena, "\n")] = '\0';

        //strlen recorre el string, y en el caso que encuentra que hay una letra y conincida con n o b, la guarda en al variable eleccion
        if(strlen(cadena) == 1 && (cadena[0] == 'N' || cadena[0] == 'n' || cadena[0] == 'B' || cadena[0]== 'b')){ 
            eleccion = cadena[0];
            break;
        }else{
            printf("\n¡Entrada invalida! Solo se debe de ingresar los caracteres N / B.\n"); 
        }
 	}

    if(eleccion == 'N' || eleccion == 'n'){   //asigna los caracteres a los jugadores
        colorJugador1 = 'N';
        colorSistema = 'b';
    }else if(eleccion == 'B' || eleccion == 'b'){
        colorJugador1 = 'b';
        colorSistema = 'N';
    }

    printf("\n¡Jugador 1 (%s), juega con fichas: %c!\n", nombreJugador1, colorJugador1);
    printf("¡El sistema, juega con fichas: %c!\n", colorSistema);

}

void sorteoJcE(){
    turno = rand()%2;//Randomiza 0 y 1

	//queda claro que siempre que turno0 sea 0 le va a tocar al humano
	// y cuando turno0 sea 1 le tocará a la máquina.
    if(turno == 0){
		printf("\n¡El primer turno le pertenece a %s!\n", nombreJugador1);
    }else{
		printf("\n¡El primer turno le pertenece al sistema!\n");
    }
}

void movimientoHumanoJcE(char colorDeTurno){ 
	int fila; 
	char columna; 

   	marcarMovimientosPosibles(colorDeTurno);
	mostrarTablero();
	limpiaLosAsteriscos();

    int cantFichasBlancas = 0;
    int cantFichasNegras = 0;
    obtenerEstadoTablero(&cantFichasBlancas, &cantFichasNegras);
    printf("\nFichas blancas: %d\nFichas negras: %d\n", cantFichasBlancas, cantFichasNegras);    

	//se entiende que el jugador1 siempre representa al humano
	while(1){ 
		printf("\nSeleccione fila (1-8): ");

        while(scanf("%d", &fila) != 1){
            printf("\n¡Solo se permiten números!\nIngreselo de vuelta: ");
            while(getchar() != '\n') continue;
            continue;
        }
	
		printf("Seleccione columna (A - H): "); scanf(" %c", &columna); 
		while(getchar() != '\n'); 
		columna = toupper(columna); 
	
		if(!coordenadaValida(columna, fila)){ 
			printf("\n¡Casillero invalido, no hubo captura de fichas!\n");
            printf("\nVolvé a intentar.\n");
			continue; 
		} 

		int filaArray = fila - 1; 
		char columnaArray = toupper(columna) - 'A'; 
	
		if(movimientoEsValido(filaArray, columnaArray, colorJugador1)){ 
			aplicoMovimiento(filaArray, columnaArray, colorJugador1);
			break;
		}else{
			printf("\n¡Movimiento Invalido, no hubo captura de fichas!\n");
			printf("\nVolvé a intentar.\n");
 		}	 
	} 
} 

void movimientoMaquinaJcE(){
    int mejorValorSeguro = -1;
    int mejorFilaSegura = -1;
    int mejorColumnaSegura = -1;

    int mejorValorPeligroso = -1;
    int mejorFilaPeligrosa = -1;
    int mejorColumnaPeligrosa = -1;

    if(esquinaLibreJcE()){
        return;
    }

	for(int fila = 0; fila < n; fila++){
		for(int columna = 0; columna < n; columna++){					
			if(movimientoEsValido(fila, columna, colorSistema)){
                int valor = cantidadVolteosJcE(fila, columna, colorSistema);

                if(movimientoPeligrosoJcE(fila, columna)){
                    if(valor > mejorValorPeligroso){
                        mejorValorPeligroso = valor;
                        mejorFilaPeligrosa = fila;
                        mejorColumnaPeligrosa = columna;
                    }    
                }else{
                    if(valor > mejorValorSeguro){
                        mejorValorSeguro = valor;
                        mejorFilaSegura = fila;
                        mejorColumnaSegura = columna;
                    }
                }
            }
    	}
    }
    
    if(mejorValorSeguro != -1){
        aplicoMovimiento(mejorFilaSegura, mejorColumnaSegura, colorSistema);      
    }else if(mejorValorPeligroso != -1){
        aplicoMovimiento(mejorFilaPeligrosa, mejorColumnaPeligrosa, colorSistema);
    }
}

//maximiza la cantidad de fichas que puede voltear en un movimiento
int cantidadVolteosJcE(int fila, int columna, char colorDeTurno){
    if(tablero[fila][columna] != espacioVacio) return -1;
    char colorHumano = (colorDeTurno=='b')?'N':'b'; 

    int totalVolteos = 0;

    for(int direcciones = 0; direcciones < 8; direcciones++){
        int x = direccFil[direcciones];
        int y = direccCol[direcciones];
        
        int contadorDirecciones = 0;
        while(x >= 0 && x < n && y >= 0 && y < n && tablero[x][y] == colorHumano){
            contadorDirecciones++;
            x += direccFil[direcciones];
            y += direccCol[direcciones];
        }

        if(x >= 0 && x < n && y >= 0 && y < n && tablero[x][y] == colorDeTurno){
           totalVolteos += contadorDirecciones;       
        }
    }
    return totalVolteos;
}

// Se entiende que en el othello para ganar posicion se intenta jugar en las esquinas
bool esquinaLibreJcE(){
    int coordenadas[4][2] = {{0,0}, {0, n-1}, {n-1, 0}, {n-1, n-1}};

    int mejorValor = -1;
    int mejorFila = -1;
    int mejorColumna = -1;

    for(int i = 0; i < 4; i++){
        int filaEsquina = coordenadas[i][0];
        int columnaEsquina = coordenadas[i][1]; 

        if(movimientoEsValido(filaEsquina, columnaEsquina, colorSistema)){
            int valor = cantidadVolteosJcE(filaEsquina, columnaEsquina, colorSistema);
            if(valor > mejorValor){
                mejorValor = valor;
                mejorFila = filaEsquina;
                mejorColumna = columnaEsquina;
            }
        }
    }
    if(mejorValor != -1){
        aplicoMovimiento(mejorFila, mejorColumna, colorSistema);
        return true;
    }else{
        return false;
    }
}

//un movimiento peligroso es jugar en las casillas adyacentes a la de las esquinas
//ya que en la siguiente jugada muy probablemente pierdas la misma, entonces la IA intenta
//evitarlos a toda costa, si no lo queda otra lo juega igual.
bool movimientoPeligrosoJcE(int fila, int columna){

    if(tablero[0][0] == espacioVacio){
        if( (fila == 0 && columna == 1) || 
            (fila == 1 && columna == 0) ||
            (fila == 1 && columna == 1) ) 
            return true;
    } 

    if(tablero[0][n-1] == espacioVacio){
        if( (fila == 0 && columna == n-2) || 
            (fila == 1 && columna == n-1) ||
            (fila == 1 && columna == n-2) ) 
            return true;
    }

    if(tablero[n-1][0] == espacioVacio){
        if( (fila == n-2 && columna == 0) || 
            (fila == n-1 && columna == 1) ||
            (fila == n-2 && columna == 1 ) ) 
            return true;
    }

    if(tablero[n-1][n-1] == espacioVacio){
        if( (fila == n-2 && columna == n-1) || 
            (fila == n-1 && columna == n-2) ||
            (fila == n-2 && columna == n-2) ) 
            return true;
    }

    return false;
}
//<====================FIN DE LAS FUNCIONES JcE====================>


//<====================FUNCIONES FUNDAMENTALES DEL PROGRAMA====================>
bool soloLetras(char texto[t]){
    for(int i = 0; texto[i] != '\0'; i++){
        if(!isalpha(texto[i])){
            return false; //quiere decir que encontró un caracter que no es letra.
        }
    }
	return true;
}


void inicializaTablero(){
    for(int fila = 0; fila < n; fila++){
        for(int col = 0; col < n; col++){
            tablero[fila][col] = espacioVacio; //forma la matriz con espacios vacios, que en este caso serian los guiones.
        }
    }

    int comienzoRand = rand()%2;
    //a esos espacios vacios con el -, añade las fichas de inicializacion en el juego.
    if(comienzoRand == 0){
    	tablero[3][3] = fichaBlanca;
    	tablero[3][4] = fichaNegra;
    	tablero[4][3] = fichaNegra;
    	tablero[4][4] = fichaBlanca;
   }else{                            //este es el sorteo del inicio aleatorio que se propuso en el trabajo
        tablero[3][3] = fichaBlanca;
        tablero[4][3] = fichaBlanca;
        tablero[3][4] = fichaNegra;
        tablero[4][4] = fichaNegra;
    }
}


void mostrarTablero(){
    printf("\n");
    printf("  ");
	for(int columnas = 0; columnas < n; columnas++){
		printf(" %c", 'A' + columnas); //imprime las columnas desde la A hasta la H
    }

    printf("\n");
    for(int filas = 0; filas < n; filas++){ //ESTE FOR REPRESEMTA DE FORMA REAL EL TABLERO 8x8
        printf(" %d", filas + 1); //imprime la serie de numeros desde el 1 al 8

        for(int col = 0; col < n; col++){
            printf(" %c", tablero[filas][col]); //imprime los espacios vacios para rellenar con las fichas
        }
        
        printf("\n"); //esto hace que los numero se conviertan en filas
    }
}


bool coordenadaValida(char columna, int fila){
    columna = toupper(columna); //esta funcion convierte cualquier letra minuscula a letra mayuscula
    return (columna >= 'A' && columna <= 'H') && (fila >= 1 && fila <= 8);
}


bool movimientoEsValido(int fila, int col, char colorDeTurno){ 
    if(tablero[fila][col] != espacioVacio) return false; //si ese casillero esta ocupado, movimiento inválido (false)
        
    //defino los colores que cada jugador lleva en ese turno
    char oponente = (colorDeTurno=='b')?'N':'b';	//color del oponente


    for(int dir = 0; dir < 8; dir++){
        int x = fila + direccFil[dir];
        int y = col + direccCol[dir];
        bool hayOponente = false; 
        
		//Busca si hay una ficha de oponente en todos los movimientos posibles, hasta que en el siguiente while, busca tambien
		//hacia todas las direcciones, pero desde la ficha del oponente, y en el caso que encuentra una ficha del aliado, se vuelve verdadera

        while(x >= 0 && x < n && y >= 0 && y < n && tablero[x][y] == oponente){
        	x += direccFil[dir];
        	y += direccCol[dir];
        	hayOponente = true;
        }

        if(hayOponente && x >= 0 && x < n && y >= 0 && y < n && tablero[x][y] == colorDeTurno){
        	return true;
        }

    }
    
    return false; //no hay forma de capturar ninguna ficha
}

void aplicoMovimiento(int fila, int col, char colorDeTurno){
    char oponente = (colorDeTurno=='b')?'N':'b';

	int fichasComidas = 0;
	tablero[fila][col] = colorDeTurno; //pone la ficha en el casillero seleccionado

    for(int dir = 0; dir < 8; dir++){
    	//Busca si hay una ficha de oponente en todos los movimientos posibles, si la encunetra
    	//tiene oponente entre medio sigue siendo falso, hasta que en el siguiente while, busca tambien
    	//hacia todas las direcciones, pero desde la ficha del oponente, y en el caso que encuentra una ficha del aliado, se vuelve verdadera.
        int x = fila + direccFil[dir];
        int y = col + direccCol[dir];
        int xAvanzar = fila + direccFil[dir];
        int yAvanzar = col + direccCol[dir];

        bool tieneOponenteEntreMedio = false;    

        while(x >= 0 && x < n && y >= 0 && y < n && tablero[x][y] == oponente){
        	x += direccFil[dir];
        	y += direccCol[dir];
        	tieneOponenteEntreMedio = true;
        }
		//este if lo que haces es avanzar convirtiendo las fichas enemigas en aliadas, hasta que se encuentra
		//con la ficha aliada que estaba capturando las enemigas
        if(tieneOponenteEntreMedio && x >= 0 && x < n && y >= 0 && y < n && tablero[x][y] == colorDeTurno){
            while(xAvanzar != x || yAvanzar != y){
                tablero[xAvanzar][yAvanzar] = colorDeTurno;
                fichasComidas++;
                xAvanzar += direccFil[dir];
                yAvanzar += direccCol[dir]; 
            }
        }
    }
}

bool hayMovimientoPara(char color){
    for(int fila=0;fila<n;fila++)
        for(int columna=0;columna<n;columna++)
            if(tablero[fila][columna]==espacioVacio && movimientoEsValido(fila,columna,color))
                return true;
    return false;
}

void marcarMovimientosPosibles(char colorDeTurno){
    for(int fila = 0; fila < n; fila++){ //inserta un asterisco en cada lugar del tablero que haya un movimiento válido para el jugador de turno
        for(int columna = 0; columna < n; columna++){
            if(tablero[fila][columna] == espacioVacio && movimientoEsValido(fila, columna, colorDeTurno)){
                tablero[fila][columna] = '*';
            }
        }
    }
}

void limpiaLosAsteriscos(){
	for(int fila = 0; fila < n; fila++){ //limpia el asterisco antes puesto en el tablero
		for(int columna = 0; columna < n; columna++){
    		if(tablero[fila][columna] == '*'){
        		tablero[fila][columna] = espacioVacio;
        	}
    	}
	}
}

void obtenerEstadoTablero(int *contadorBlancas, int *contadorNegras){
    for(int fila=0;fila<n;fila++){
        for(int columna=0;columna<n;columna++){
            (*contadorBlancas) += (tablero[fila][columna] == fichaBlanca);
            (*contadorNegras) += (tablero[fila][columna] == fichaNegra);
        } 
    }
}

void estadisticaPartida(){
    int puntaje1 = 0;
    int puntaje2 = 0;
    bool tableroLleno = true;

   char color2;

    // Si estamos en JcE usar colorSistema
    if(strcmp(nombreJugador2,"") == 0){
        color2 = colorSistema;
    }else{
        color2 = colorJugador2;
    }

    for(int filas = 0; filas < n; filas++){
        for(int columnas = 0; columnas < n; columnas++){
            if(tablero[filas][columnas] == colorJugador1){
                puntaje1++;
            }else if(tablero[filas][columnas] == color2){
            	puntaje2++;
            }
        }
    }
    

    for(int filas = 0; filas < n; filas++){
        for(int columnas = 0; columnas < n; columnas++){
            if(tablero[filas][columnas] == espacioVacio){
                tableroLleno = false;
                break;
            }
        }
    	if(!tableroLleno) break; //esto frena el for externo
    }

	printf("\n\no===> PARTIDA FINALIZADA ");
    if(tableroLleno){
        printf("CON TABLERO LLENO <===o\n");
    }else{
        printf("<===o\n");
    }

    if(puntaje1 > puntaje2){
        printf("\no===>> ¡EL GANADOR ES %s (%c) CON %d FICHAS!\n\n", nombreJugador1, colorJugador1, puntaje1);
    }else if(puntaje2 > puntaje1){
    	if(strcmp(nombreJugador2,"") == 0){
    		printf("\n¡EL GANADOR ES EL SISTEMA (%c) CON %d FICHAS!\n\n", color2, puntaje2);
    	}else{
    		printf("\no===>> ¡EL GANADOR ES %s (%c) CON %d FICHAS!\n\n", nombreJugador2, colorJugador2, puntaje2);
    	}	
    }else if(puntaje1 == puntaje2){
        printf("\no===>> ¡HUBO EMPATE!\n\n");
    }

}

void movimientosFinales(){
    estadisticaPartida();

    int eleccion;//es para el switch
    printf("o===> OPCIONES <===o\n\n");
    printf("1. Menu principal.\n");
    printf("2. Salir.");

    do{
        printf("\n\nSeleccione -> ");
        scanf("%d", &eleccion);
        if(eleccion < 1 || eleccion > 2){
            printf("\nEl numero NO está entre las opciones que se solicitaron.\n");
            printf("Reinsertelo por aca: ");
        }
    }while(eleccion < 1 || eleccion > 2);

    switch(eleccion){ 
        case 1: return;
        break;
        case 2: exit(0);
    }
}

//<====================FIN DE LAS FUNCIONES FUNDAMENTALES DEL PROGRAMA====================>






