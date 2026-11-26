/**************************************************************************************************
* TITULO: PROYECTO_18	                                                                 		  *
* OBJETIVO: Juego del ahorcado																	  *
* AUTOR: Sergio Rodríguez Muñoz		                                                    	      *
* FECHA INICIO: 18/01/2024                                                             	          *
* FECHA ULTIMA MODIFICACIÓN: 04/01/2024                                            				  *
**************************************************************************************************/
/////////////
//LIBRERIAS/
///////////
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h> 
#include <conio.h>
#include <locale.h>
#include <string.h>

////////////////////
//TABLA DE COLORES/
//////////////////

enum Colores // Listado de colores (La letra "L" al inicio, indica que es un color más claro que su antecesor).
{
 BLACK = 0,
 BLUE = 1,
 GREEN = 2,
 CYAN = 3,
 RED = 4,
 MAGENTA = 5,
 BROWN = 6,
 LGREY = 7,
 DGREY = 8,
 LBLUE = 9,
 LGREEN = 10,
 LCYAN = 11,
 LRED = 12,
 LMAGENTA = 13,
 YELLOW = 14,
 WHITE = 15
};

void Color(int fondo, int texto) // Función para cambiar el color del fondo y/o pantalla
{
    int Nuevo_Color;
     HANDLE Consola = GetStdHandle(STD_OUTPUT_HANDLE); // Tomamos la consola.

     // Para cambiar el color, se utilizan números desde el 0 hasta el 255.
     // Pero, para convertir los colores a un valor adecuado, se realiza el siguiente cálculo.
     Nuevo_Color = texto + (fondo * 16);

     SetConsoleTextAttribute(Consola, Nuevo_Color); // Guardamos los cambios en la Consola.
     
     //Cambiar el color a partir de ese momento sería por ejemplo: Color(YELLOW,WHITE); //Color de fondo amarillo y del texto blanco
}

//////////////////////
//VARIABLES GLOBALES/
////////////////////

int menu=4,ganar,error,correcto=0,z=0,q=1,ganadas=0,perdidas=0;
char adivinar[100], palabra[100];

////////////////////////////////////////////////
//FUNCIONES DE PLANTILLA PARA GOTOXY Y PANTALLA/
////////////////////////////////////////////////

//Función para posicionar el cursor en la pantalla en unas coordenadas
 void gotoxy(int x,int y){  
      HANDLE hcon;  
      hcon = GetStdHandle(STD_OUTPUT_HANDLE);  
      COORD dwPos;  
      dwPos.X= x;  
      dwPos.Y= y;  
      SetConsoleCursorPosition(hcon,dwPos);  
 } 
 
//Función para ocultar el cursor parpadeante
void OcultarCursor()
{
   HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
   CONSOLE_CURSOR_INFO info;
   info.dwSize = 100;
   info.bVisible = FALSE;
   SetConsoleCursorInfo(consoleHandle, &info);
} 
 
//Función para mostrar el cursor parpadeante
void MostrarCursor()
{
   HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
   CONSOLE_CURSOR_INFO info;
   info.dwSize = 100;
   info.bVisible = TRUE;
   SetConsoleCursorInfo(consoleHandle, &info);
} 
//Función para ajustar la ventana de la consola (CMD) a un ancho y alto específico en caracteres
bool AjustarVentana(int Ancho, int Alto) {
	_COORD Coordenada;
	Coordenada.X = Ancho;
	Coordenada.Y = Alto;

	_SMALL_RECT Rect;
	Rect.Top = 0;
	Rect.Left = 0;
	Rect.Right = Ancho - 1;
	Rect.Bottom = Alto - 1;

	// Obtener el controlador de la consola
	HANDLE hConsola = GetStdHandle(STD_OUTPUT_HANDLE);

	// Ajustar el buffer al nuevo tamaño
	SetConsoleScreenBufferSize(hConsola, Coordenada);

	// Cambiar tamaño de consola a lo especificado en el buffer
	SetConsoleWindowInfo(hConsola, TRUE, &Rect);
	return TRUE;
} 

////////////////////////
//FUNCIONES PERSONALES//
////////////////////////

////////////
//DIBUJOS//
//////////

//ESTRUCTURA PRINCIPAL
//////////////////////
void estructura()
{
	Color(BLACK,LGREY);
	int j; 
	setlocale(LC_ALL,"C");
	for(j=30;j<55;j++)
	{
		gotoxy(j,15);printf("%c",220);
	}
	for(j=5;j<16;j++)
	{
		gotoxy(50,j);printf("%c",219);
	}
	for(j=40;j<50;j++)
	{
		gotoxy(j,5);printf("%c",220);
	}
	setlocale (LC_ALL,"Spanish");
	Color(BLACK,WHITE);
}

//PERSONAJE (PARTES)
////////////////////
void cuerda()
{
	Color(BLACK,BROWN);
	int j;
	setlocale(LC_ALL,"C");
	for(j=6;j<8;j++)
	{
		gotoxy(41,j);printf("%c",221);
	}
	Color(BLACK,WHITE);
	setlocale (LC_ALL,"Spanish");
}
void cabeza()
{
	setlocale(LC_ALL,"C");
	gotoxy(41,8);printf("%c",226);
	setlocale (LC_ALL,"Spanish");
}
void cuerpo()
{
	Color(BLACK,GREEN);
	gotoxy(41,9);printf("|");
	gotoxy(41,10);printf("|");
	Color(BLACK,WHITE);
}
void brazoI()
{
	gotoxy(40,9);printf("/");
}
void brazoII()
{
	gotoxy(42,9);printf("/");
}
void piernaI()
{
	Color(BLACK,LBLUE);
	gotoxy(40,11);printf("|");
	Color(BLACK,WHITE);
}
void piernaII()
{
	Color(BLACK,LBLUE);
	gotoxy(42,11);printf("|");
	Color(BLACK,WHITE);
}

//MARCOS
////////

void PintarMarco()
{
	Color(BLACK,YELLOW);
	int j;
	setlocale(LC_ALL,"C");
	gotoxy(1,1);printf("%c",201);
	gotoxy(80,1);printf("%c",187);
	gotoxy(1,24);printf("%c",200);
	gotoxy(80,24);printf("%c",188);
	for(j=2;j<24;j++){
		gotoxy(1,j);printf("%c",186);
		gotoxy(80,j);printf("%c",186);
	}
	for(j=2;j<80;j++){
		gotoxy(j,1);printf("%c",205);
		gotoxy(j,24);printf("%c",205);
		gotoxy(j,20);printf("%c",205);
	}
	gotoxy(1,20);printf("%c",204);
	gotoxy(80,20);printf("%c",185);
	Color(BLACK,WHITE);
	setlocale (LC_ALL,"Spanish");
}
void marcos()
{
	Color(BLACK,YELLOW);
	int j;
	setlocale(LC_ALL,"C");
	gotoxy(10,20);printf("%c",203);
	gotoxy(70,20);printf("%c",203);	
	
	gotoxy(10,24);printf("%c",202);
	gotoxy(70,24);printf("%c",202);
	for(j=21;j<24;j++)
	{
		gotoxy(10,j);printf("%c",186);
		gotoxy(70,j);printf("%c",186);
	}
	setlocale (LC_ALL,"Spanish");
	Color(BLACK,WHITE);
}

//PERDIDO
/////////
void completo()
{
	int j;
	setlocale(LC_ALL,"C");
	Color(BLACK,RED);
	for(j=6;j<8;j++)
	{
		gotoxy(41,j);printf("%c",221);
	}
	gotoxy(41,8);printf("%c",226);
	setlocale (LC_ALL,"Spanish");
	gotoxy(41,10);printf("|");
	gotoxy(41,9);printf("|");
	gotoxy(40,9);printf("/");
	gotoxy(42,9);printf("/");
	gotoxy(42,11);printf("|");
	gotoxy(40,11);printf("|");
	Color(BLACK,WHITE);
}
void completob()
{
	int j;
	setlocale (LC_ALL,"Spanish");
	for(j=6;j<8;j++)
	{
		gotoxy(41,j);printf(" ");
	}
	gotoxy(41,8);printf(" ");
	gotoxy(41,10);printf(" ");
	gotoxy(41,9);printf(" ");
	gotoxy(40,9);printf(" ");
	gotoxy(42,9);printf(" ");
	gotoxy(42,11);printf(" ");
	gotoxy(40,11);printf(" ");
}
void lluvia()
{
	int j;
	int q=0;
	setlocale(LC_ALL,"C");
	for(j=2;j<80;j++)
	{
		Color(BLACK,GREEN);
		gotoxy(j,20);printf("%c",205);
		Color(BLACK,WHITE);
	}
	for(j=2;j<80;j++)
	{
		gotoxy(j,2);printf("%c",178);
	}
	for(j=2;j<80;j++)
	{
		gotoxy(j,3);printf("%c",176);
	}
	setlocale (LC_ALL,"Spanish");
	gotoxy(40,18);printf("RIP");
	gotoxy(43,18);printf("|");
	gotoxy(39,18);printf("|");
	gotoxy(43,19);printf("|");
	gotoxy(39,19);printf("|");
	gotoxy(43,20);printf("|");
	gotoxy(39,20);printf("|");
	gotoxy(40,17);printf("-");
	gotoxy(41,17);printf("-");
	gotoxy(42,17);printf("-");
	for(q=4;q<25;q++)
	{
		if(q%2==1)
		{
			for(j=1;j<80;)
			{  Color(BLACK,BLUE);
				gotoxy(j,q);printf("/");
				Color(BLACK,WHITE);
				j+=4;  
			}	
		}

	}
	gotoxy(22,22);printf("(pulsa cualquier tecla para continuar)");
}
void lluviaB()
{
	int j;
	int q;
	setlocale(LC_ALL,"C");
	for(j=2;j<80;j++)
	{
		Color(BLACK,GREEN);
		gotoxy(j,20);printf("%c",205);
		Color(BLACK,WHITE);
	}
	for(j=2;j<80;j++)
	{
		gotoxy(j,2);printf("%c",178);
	}
	for(j=2;j<80;j++)
	{
		gotoxy(j,3);printf("%c",176);
	}
	setlocale (LC_ALL,"Spanish");
	gotoxy(40,18);printf("RIP");
	gotoxy(43,18);printf("|");
	gotoxy(39,18);printf("|");
	gotoxy(43,19);printf("|");
	gotoxy(39,19);printf("|");
	gotoxy(43,20);printf("|");
	gotoxy(39,20);printf("|");
	gotoxy(40,17);printf("-");
	gotoxy(41,17);printf("-");
	gotoxy(42,17);printf("-");
	for(q=4;q<25;q++)
	{
		if(q%2!=1)
		{
			for(j=2;j<80;)
			{  Color(BLACK,BLUE);
				gotoxy(j,q);printf("/");
				Color(BLACK,WHITE);
				j+=4;  
			}	
		}
	}
	gotoxy(22,22);printf("(pulsa cualquier tecla para continuar)");
}

//VICTORIA
//////////

void completoc()
{
	int j;
	setlocale (LC_ALL,"Spanish");
	Color(BLACK,LGREEN);
	gotoxy(41,16);printf("O");
	gotoxy(41,18);printf("|");
	gotoxy(41,17);printf("|");
	gotoxy(42,17);printf("%c",92);
	gotoxy(40,17);printf("/");
	gotoxy(42,19);printf("|");
	gotoxy(40,19);printf("|");
	Color(BLACK,WHITE);
	setlocale(LC_ALL,"C");
	for(j=2;j<80;j++)
	{
		Color(BLACK,GREEN);
		gotoxy(j,20);printf("%c",205);
		Color(BLACK,WHITE);
	}
	setlocale (LC_ALL,"Spanish");
	Color(BLACK,GREEN);
	gotoxy(33,22);printf("HAS GANADO");
	Color(BLACK,WHITE);
	gotoxy(22,23);printf("(pulsa cualquier tecla para continuar)");
}
void completod()
{
	int j;
	setlocale (LC_ALL,"Spanish");
	Color(BLACK,LGREEN);
	gotoxy(41,12);printf("O");
	gotoxy(41,14);printf("|");
	gotoxy(41,13);printf("|");
	gotoxy(40,12);printf("%c",92);
	gotoxy(42,12);printf("/");
	gotoxy(42,15);printf("%c",92);
	gotoxy(40,15);printf("/");
	Color(BLACK,WHITE);
	setlocale(LC_ALL,"C");
	for(j=2;j<80;j++)
	{
		Color(BLACK,GREEN);
		gotoxy(j,20);printf("%c",205);
		Color(BLACK,WHITE);
	}
	setlocale (LC_ALL,"Spanish");
	Color(BLACK,GREEN);
	gotoxy(33,22);printf("HAS GANADO");
	Color(BLACK,WHITE);
	gotoxy(22,23);printf("(pulsa cualquier tecla para continuar)");
}

//MENU
//////
void menumarco()
{
	setlocale (LC_ALL,"Spanish");
	PintarMarco();
	estructura();
	completo();
	Color(BLACK,YELLOW);
	gotoxy(35,3);printf("TOTAL: %i",ganadas+perdidas);
	Color(BLACK,GREEN);
	gotoxy(5,4);printf("GANADAS: %i",ganadas);
	Color(BLACK,RED);
	gotoxy(63,4);printf("PERDIDAS: %i",perdidas);
	Color(BLACK,LRED);
	gotoxy(38,17);printf("EL");
	gotoxy(35,18);printf("AHORCADO");
	setlocale(LC_ALL,"C");
	Color(BLACK,RED);
	gotoxy(35+8,18);printf("%c",184);
	setlocale (LC_ALL,"Spanish");
	Color(BLACK,GREEN);
	gotoxy(3,21);printf("1 ---> JUGAR (individual)");
	gotoxy(3,22);printf("2 ---> JUGAR (dos personas)");
	Color(BLACK,RED);
	gotoxy(3,23);printf("0 ---> CERRAR ");
	Color(BLACK,YELLOW);
	gotoxy(34,22);printf("SELECCION:");
	Color(BLACK,GREEN);
}
//////////
//JUEGO//
////////

//IMAGEN DE INICIO DE JUEGO 
///////////////////////////

void inicio()
{
	setlocale (LC_ALL,"Spanish");
	int i,j;
	char boton[]={"(pulsa cualquier tecla para empezar)"};
	Color(BLACK,RED);
	gotoxy(10,10);printf(" ****   *    *   ****   ***    ***   ****   ***    **** ");
	gotoxy(10,11);printf("*    *  *    *  *    *  *  *  *     *    *  *  *  *    *");
	gotoxy(10,12);printf("******  ******  *    *  ***   *     ******  *  *  *    *");
	gotoxy(10,13);printf("*    *  *    *   ****   *  *   ***  *    *  ***    **** ");
	Color(BLACK,LBLUE);
	gotoxy(18,15);printf("(pulsa cualquier tecla para empezar)");
	while(!_kbhit())
	{
		Sleep(500);
		for(i=18;i<=55;i++)
		{
			Sleep(1);
			gotoxy(i,15);printf(" ");	
		}
		j=0;
		for(i=18;i<=55;i++)
		{
			Sleep(1);
			gotoxy(i,15);printf("%c",boton[j]);
			j++;
		}
	}
	getch();
	Color(BLACK,WHITE);
}

//OBTENER PALABRA ALEATORIA
///////////////////////////

void palabraleatoria(char *palabra)
{
    system("CLS");
	int palabras_B,aleatorio;
	setlocale (LC_ALL,"Spanish");
	char palabras[][100]={"MANZANA","FRUTA","SANCHEZ","PROMETEO","BALONCESTO","FUTBOL","MESSI","CRISTIANO","TUMBA","ZAR","TRINIDAD","REY","TRUENO","RAYO","ALEMANIA","HISPANIDAD","LUIS","LLUVIA","PREMIO","MANDO","CAMARA","IDEOLOGIA","LIBRO","BOMBA","CONSOLA","TEBEO","ENCHUFE","REFLEXION","ARTE","CUADRO","GIMNASIO","PROTEINA","MERCADONA","HOMBRE","MUJER","DIBUJO","BOCETO","CHAMBA","JUAN","PERA","ROBERTO","PACO","PEZ","ANCHOA","IMITADOR","DINERO","ORO","MANHATTAN","ARBOL","PROYECTO","GUERRA","TORRE","ANIMACION","VOZ","TORRENTE","INVALIDO","CHICLE","CULTO","RANA","PERRO","MONEDA","TIGRE","TELEVISION","NO","SI","NUGGET","HISTORIA","RATON","ATOMICO","MADRID","ROMA","ATENAS","CHICAGO","ALAMOS"};
	srand(time(NULL));	
    palabras_B=sizeof(palabras)/sizeof(palabras[0]);
    aleatorio=rand()%palabras_B;
    char pista[][100]={"Fruta comestible.","Producto natural.","Politico","Personaje mitologico.","Deporte de canasta."," Deporte con balon."," Futbolista argentino.","Futbolista portugues.","Sepulcro funerario.","Titulo imperial.","Tres en uno."," Monarca gobernante.","Sonido atmosferico."," Descarga electrica.","Pais europeo.","Cultura hispanica.","Nombre propio.","Precipitacion acuosa.","Recompensa por merito.","Control remoto.","Dispositivo fotografico.","Conjunto de ideas.","Obra escrita."," Explosivo potente.","Dispositivo de juego."," Comic en España.","Conexión electrica.","Pensamiento profundo."," Expresion creativa.","Obra pictorica.","Centro de ejercicio.","Nutriente esencial."," Cadena de supermercados.","Ser humano masculino."," Ser humano femenino."," Representacion grafica."," Planificacion estetica.","Trabajo en Peru.","Nombre propio.","Fruta jugosa.","Nombre propio.","Nombre propio.","Animal acuatico."," Pescado salado.","Persona que imita.","Medio de cambio.","Metal precioso.","Distrito de Nueva York.","Esta en el bosque.","Plan de accion.","Conflicto armado."," Estructura elevada.","Creacion de imagenes en movimiento.","Sonido vocal.","Santiago Segura.","Persona discapacitada.","Producto masticable."," Devocion intelectual.","Anfibio saltador.","Mascota canina.","Medio de cambio."," Felino salvaje.","Medio audiovisual.","Negacion.","Afirmacion.","Hay en el KFC."," Relato pasado.","Roedor.","Componente de una bomba","Capital.","Imperio.","Antigua gran polis.","Ciudad.","Hubo un proyecto alli."};
	
	if(menu==2||menu==1)
	{
		Color(BLACK,CYAN);
		gotoxy((80-strlen(pista[aleatorio]))/2,21);printf("%s ",pista[aleatorio]);
		Color(BLACK,WHITE);
	}

    strcpy(palabra, palabras[aleatorio]);

}

//OBTENER VICTORIA
//////////////////
void victoria()
{
	ganadas+=1;
	Sleep(500);
	gotoxy(30,23);printf("                                       ");
	gotoxy(25,22);printf("                                          ");
	while(!_kbhit())
		{
			completoc();
			Sleep(300);
			system("CLS");
			completod();
			Sleep(300);
			system("CLS");
		}
	getch();
	error=8;
}

//OBTENER PERDIDA
/////////////////

void perdido()
{
	int i,e=0;
	perdidas+=1;
	for(i=0;i<3;i++)
	{
		Sleep(500);
		completob();
		Sleep(500);
		completo();
	}
	for(i=40-strlen(adivinar);i<strlen(adivinar)+42;e++)
	{

		Sleep(500);
		Color(BLACK,RED);
		gotoxy(i,23);printf("%c ",adivinar[e]);
		Color(BLACK,WHITE);
		i+=2;
	}
	Sleep(1000);
	system("CLS");
	while(!_kbhit())
	{
		lluvia();
		Sleep(100);
		system("CLS");
		lluviaB();
		Sleep(100);
		system("CLS");
	}
	getch();
}

//REINICIO ENTRE PARTIDAS
/////////////////////////

void reiniciar()
{
	int i;
	q=1;
	menu=4;
	for(i=0;i<=100;i++)
	{
		palabra[i]=0;
	}
}

//MENU PRINCIPAL
////////////////

void menu_A(int &menu)
{
	char pista[100];
	menumarco();
	while(menu>=3)
	{
		Color(BLACK,LBLUE);
   		gotoxy(45,22);scanf("%i",&menu);
   		
//menu=2;
   		
   		Color(BLACK,WHITE);
   		if(menu==0)
   		{
			break;
		}
		if(menu==2)
		{
	   		gotoxy(3,22);printf("                           ");
	   		gotoxy(3,21);printf("                         ");
	   		gotoxy(3,23);printf("              ");
	   		gotoxy(34,22);printf("SELECCION:   ");
			Color(BLACK,RED);
			gotoxy(3,21);printf("DIFICIL ----> 3");
			Color(BLACK,YELLOW);
			gotoxy(3,22);printf("NORMAL ----> 2");
			Color(BLACK,GREEN);
			gotoxy(3,23);printf("FACIL ----> 1");
			Color(BLACK,LBLUE);
			
//menu=2;
			
			gotoxy(45,22);scanf("%i",&menu);
			fflush(stdin);
			Color(BLACK,DGREY);
			gotoxy(34,22);printf("            ");
			Color(BLACK,WHITE);
	   		gotoxy(36,22);printf("PALABRA: ");
	   		Color(BLACK,BLUE);
   			scanf("%[^\n]",adivinar);
			fflush(stdin);

			//[^\n]
			//[^.]
			
			Color(BLACK,WHITE);
			if(menu==2||menu==1)
			{
				gotoxy(36,22);printf("                                            ");
				gotoxy(36,22);printf("PISTA: ");
				Color(BLACK,BLUE);
				scanf("%[^\n]",pista);
				system("CLS");
				Color(BLACK,CYAN);
				gotoxy((80-strlen(pista))/2,21);printf("%s ",pista);
				Color(BLACK,WHITE);
			}else
				{
					system("CLS");
				}


			break;
		}
		if(menu==1)
   		{
   			gotoxy(3,22);printf("                           ");
	   		gotoxy(3,21);printf("                         ");
	   		gotoxy(3,23);printf("              ");
	   		gotoxy(34,22);printf("            ");
	   		Color(BLACK,YELLOW);
			gotoxy(34,22);printf("SELECCION:");
			Color(BLACK,RED);
			gotoxy(3,21);printf("DIFICIL ----> 3");
			Color(BLACK,YELLOW);
			gotoxy(3,22);printf("NORMAL ----> 2");
			Color(BLACK,GREEN);
			gotoxy(3,23);printf("FACIL ----> 1");
			Color(BLACK,LBLUE);
			gotoxy(45,22);scanf("%i",&menu);
			Color(BLACK,WHITE);
			palabraleatoria(adivinar);
			break;
		}
		gotoxy(45,22);printf("     ");	
	}
}

//OCULAR ENTRE _ LA PALABRA
///////////////////////////

void ocultar()
{
	setlocale (LC_ALL,"Spanish");
	int i;
	for(i=0;i<strlen(adivinar);i++)
	{
		if(adivinar[i]==' ')
		{
			ganar+=1;
			q+=1;
			palabra[q]=' ';
		}else
			{
				Color(BLACK,YELLOW);
				gotoxy(40-strlen(adivinar)+2*i,23);printf("_ ");
				Color(BLACK,WHITE);
			}
	}

}

//OBTENER SI LA LETRA ESTA REPETIDA O SI ESTA EN LA PALABRA
///////////////////////////////////////////////////////////

void confirmacion(char *palabra)
{
	setlocale (LC_ALL,"Spanish");
	int i,repeticion=0,k,l;
	z=0;
	for(k=1;k<=q;k++)
	{
		if(palabra[0]==palabra[k])
		{
			if(menu==3||menu==2)
			{
				correcto+=1;
				z=0;	
			}
			l=0;
			break;
		}else
			{
				l=1;
			}
	}
	if(l==1)
	{
		for(i=i;i<=strlen(adivinar);i++)
		{
			if(toupper(palabra[0])==toupper(adivinar[i]))
			{
				repeticion=1;
				correcto=0;
				continue;
			}else
				{
					repeticion=0;
					z=0;
				}
		}
		if(repeticion==0)
		{
			for(i=0;i<strlen(adivinar);i++)
			{
				if(toupper(palabra[0])==toupper(adivinar[i]))
				{
					Color(BLACK,GREEN);
					gotoxy(40-strlen(adivinar)+2*i,23);printf("%s ",palabra);
					Color(BLACK,WHITE);
					correcto=0;
					ganar+=1;
					q+=1;
					palabra[q]=palabra[0];
					z=1;
				}else
					{
						correcto+=1;
					}
			}
		}
	}

}

//RESTO DEL PROGRAMA 
////////////////////

void juego()
{
	setlocale (LC_ALL,"Spanish");
	int i,repeticion=0;
	Color(BLACK,GREEN);
	gotoxy(73,20);printf("letra");
	Color(BLACK,RED);
	gotoxy(2,20);printf("Intentos");
	gotoxy(5,22);printf("%i",7-error);
	Color(BLACK,WHITE);
	marcos();
	gotoxy(75,22);palabra[0]=getch();printf("%s",palabra);
	Color(BLACK,WHITE);
	confirmacion(palabra);
	if(correcto>0&&z==0)
	{
		error+=1;
		Color(BLACK,WHITE);
		gotoxy(5,22);printf("%i",7-error);
		Color(BLACK,WHITE);
		switch(error)
		{
			case 1: cuerda();break;						
			case 2: cabeza();break;						
			case 3: cuerpo();break;						
			case 4: brazoI();break;
			case 5: brazoII();break;						
			case 6: piernaI();break;
			case 7: piernaII();error=8;break;						
			default: break;
		}
		if(error==8)
		{
			perdido();
		}
	}
	correcto=0;
	z=0;
	
	if(ganar==strlen(adivinar))
	{
		victoria();
	}
	

}

/////////////////////
//PROGRAMA PRINCIPAL/
/////////////////////

int main()
{
	AjustarVentana(81,25);	//Ajustamos el tamaño de la ventana de la consola (modificar según necesidad)
	OcultarCursor();		//Ocultamos el cursor parpadeante, queda muy feo que se vea	
	setlocale (LC_ALL,"Spanish");
	
   inicio();
   while(menu>=1)
   {
   		ganar=0;
   		reiniciar();
   		system("CLS");
   		menu_A(menu);
		if(menu>0)
		{
			error=0;
			PintarMarco();
			marcos();
			estructura();
			ocultar();
			while(error<8)
			{
				juego();
			}
		}
	}
	MostrarCursor(); 
	return 0;
}
