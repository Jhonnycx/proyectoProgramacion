#include <stdio.h>
#include <math.h>
#include <windows.h>
#define G 9.81

void puntoMuerto(double pCosto, double cFijo, double clineal, double cCuadratico){
	double a = cCuadratico; 
	double b = clineal - pCosto; 
	double c = cFijo; 
	double D = (b*b) - 4*a*c;
	double x1, x2;

	if(D > 0){
		x1 = (-b + sqrt(D))/(2*a);
		x2 = (-b - sqrt(D))/(2*a);
		if(x1 > x2){
			printf("\n\t\t\t%.2f es tu limite de saturacion, producir mas piezas genera mas perdidas", x1);
			printf("\n\t\t\t%.2f es tu umbral minimo, producir menos piezas genera perdidas", x2);
		} else{
			printf("\n\t\t\t%.2f es tu limite de saturacion, producir mas piezas genera mas perdidas", x2);
			printf("\n\t\t\t%.2f es tu umbral minimo, producir menos piezas genera perdidas", x1);
		}
	} else if(D == 0){
		printf("\n\t\t\tNo hay ganancias ni perdidas");
		printf("\n\t\t\tx(numero de piezas) = %.2f",(-b)/(2*a));

	} else {
		printf("\n\t\t\tNunca hay ganancias, el negocio no es rentable");
	}

}

void caidaLibre(double y0, double v0){
	double t = 0;
	double a = -0.5*G, b = v0,  c = -y0;
	double D = (b*b) - 4*a*c;
	if(D < 0){
		printf("\t\t\tLa velocidad inicial no basta para llegar");

	} else if(D > 0) {
		D = sqrt(D);
		t = (-b + D)/(2*a);
		if(t > 0){
			printf("\t\t\t\tt = %.2lf (s)\n", t);
		} else {
			printf("\t\t\t\tt = %.2lf (s)\n", ( -b - D ) / ( 2 * a));
		}
	} else {
		 printf("\t\t\tLa altura que ingresaste es la altura maxima \n");
		 printf("\t\t\t\tt = %.2lf (s)", (-b) / (2 * a));
	}

}

 double aproximacion_pi(){
	double actual = 0.0, anterior = 0.0;
	int signo = 1;
	long long i = 1;
	while(true){
		actual += signo * (4.0 / ((2 * i)*((2*i) + 1)*((2*i) + 2)));
		signo *= -1;

		if(i > 1 && fabs(actual - anterior) < 1e-12) {
			break;
		}
		anterior = actual;
		i++;

	}
	return 3.0 + actual;
}

long long nNaturales(long long n){
	return (n * (n + 1)) / 2;
}

long long nCuadrados(long long n){
	return (n * (n + 1))*(2 * n + 1) / 6;
}

double serieArmonica(){
	double actual = 0.0, anterior = 0.0;
	long long i = 1;
	while(true){
		actual += 1.0 / i;

		if(i > 1 && fabs(actual - anterior) < 1e-7) {
			break;
		}
		anterior = actual;
		i++;

	}
	return actual;
}

long long serieGeometrica(long long n){
	/*
	Desplazamiento de bits para calcular 2^(n+1) - 2 sin usar pow
	Esto es más eficiente y evita problemas de precisión con números grandes
	1LL es el numero uno forzado a tipo long long
	la operación << desplaza los bits a la izquierda, lo que equivale a multiplicar por 2
	esto es lo mismo que si en nuestro sistema decimal, agregaramos un cero al final de un numero 
	por ejemplo (5 -> 50) o (3 -> 30)
	el numero 1 en 8 bits es: 00000001
	si utilizamos la operación << 1, el resultado es: 00000010 (que es 2 en decimal)
	que es lo mismo que multiplicar 1 por 2^1 = 2
	si utilizamos la operación << 2, el resultado es: 00000100 (que es 4 en decimal)
	que es lo mismo que multiplicar 1 por 2^2 = 4
	la operacion << (n + 1) desplazamos n + 1 unidades a la izquierda, lo que equivale a multiplicar por 2^(n + 1)
	*/
	return (1LL << (n + 1)) - 2;
}

float distancia_puntos(float x1, float y1, float x2, float y2) {
	return sqrt(pow((x2 - x1), 2) + pow((y2 - y1), 2));
}

void es_primo(int num) {
	if (num == 1) {
		printf("El numero %i no es primo", num);
		
	} else if(num == 2){
		printf("El numero %i es primo", num);

	} else if(num % num == 0 && num % 1 == 0) {
		printf("El numero %i no es primo", num);
		
	} else {
		printf("El numero %i no es primo", num);
	
}
}

struct Fig {
	float area;
	float perimetro;
	float r, l1, l2, at, bt, a, b;
	float hl, c;
};

float aCirculo(struct Fig figura) {
	return 3.1415 * (pow(figura.r, 2));
}

float pCirculo(struct Fig figura) {
	return 2 * 3.1415 * figura.r;
}

float aCuadrado(struct Fig figura) {
	return figura.l1 * figura.l2;
}

float pCuadrado(struct Fig figura) {
	return (2 * figura.l1) + (2 * figura.l2);
}

float aTriangulo(struct Fig figura) {
	return (figura.bt * figura.at) / 2;
}

float pTriangulo(struct Fig figura) {
	return figura.a + figura.b + figura.bt;
}

float aHexagono(struct Fig figura) {
	return ((3 * sqrt(3)) / 2) * (pow(figura.hl, 2));
}

float pHexagono(struct Fig figura) {
	return 6 * figura.hl;
}

void menu_figuras() {
	int opc = 0;
	struct Fig figura;
	

    do {
        system("cls");
        printf("\n\t\t\tMenu");
        printf("\n\t1. Circulo");
        printf("\n\t2. Cuadrado");
        printf("\n\t3. Triangulo");
        printf("\n\t4. Hexagono");
        printf("\n\t5. Salir");
        printf("\n\tDigita tu opcion:");
        scanf_s("%i", &opc);


		switch (opc) {
		case 1:
			system("cls");
			printf("\t\nDigita el radio: ");
			scanf_s("%f", &figura.r);
			printf("El area del circulo es: %.2f", aCirculo(figura));
			printf("\nEl perimetro del circulo es: %.2f", pCirculo(figura));
			Sleep(3000);
			break;

		case 2:
			system("cls");
			printf("\t\nDigita un lado: ");
			scanf_s("%f", &figura.l1);
			printf("\t\nDigita la base: ");
			scanf_s("%f", &figura.l2);
			if (figura.l1 != figura.l2) {
				printf("El area del rectangulo es: %.2f", aCuadrado(figura));
				printf("\nEl perimetro del rectangulo es: %.2f", pCuadrado(figura));
				Sleep(3000);
			}
			else {
				printf("El area del cuadrado es: %.2f", aCuadrado(figura));
				printf("\nEl perimetro del cuadrado es: %.2f", pCuadrado(figura));
				Sleep(3000);
			}
			break;

		case 3:
			system("cls");
			printf("\t\nDigita la altura: ");
			scanf_s("%f", &figura.at);
			printf("\t\nDigita la base: ");
			scanf_s("%f", &figura.bt);
			printf("\t\nDigita un lado: ");
			scanf_s("%f", &figura.a);
			printf("\t\nDigita el otro lado: ");
			scanf_s("%f", &figura.b);
			printf("El area del triangulo es: %.2f", aTriangulo(figura));
			printf("\nEl perimetro del triangulo es: %.2f", pTriangulo(figura));
			Sleep(3000);
			break;

		case 4:	
			system("cls");
			printf("\t\nDigita la longitud: ");
			scanf_s("%f", &figura.hl);
			printf("El area del hexagono es: %.2f", aHexagono(figura));
			printf("\nEl perimetro del hexagono es: %.2f", pHexagono(figura));
			Sleep(3000);
			break;
		case 5:
			printf("\t\t\nGracias!");
			Sleep(3000);
			system("cls");
			break;
		default: printf(" ERROR: %i no es una opcion en el menu", opc);
			Sleep(3000);
			break;



			}
        } while (opc != 5);
    }

void menu_appecu(){
	int opc = 0;
	double altura = 0.0, v = 0.0;
	double Costo = 0.0, Fijo = 0.0, Lineal = 0.0, Cuadratico = 0.0;
	while (opc != 4) {
		system("cls");
		printf("\n\t\t\tMenu");
		printf("\n\t1. Tiempo de impacto en caida libre");
		printf("\n\t2. Equilibrio Financiero");
		printf("\n\t3. Salir");
		printf("\n\tDigita tu opcion:");
		scanf_s("%i", &opc);

		switch (opc) {

		case 1:
			system("cls");
			printf("\n\t\t\t---------CAIDA LIBRE---------");
			printf("\n\t\t\tDigita la altura objetivo (m): ");
			scanf_s("%lf",&altura);
			printf("\n\t\t\tDigita la velocidad inicial (m/s): ");
			scanf_s("%lf",&v);
			printf("\n\t\t---------Tiempo en el que alcanza esa altura----------\n");
			caidaLibre(altura, v);
			Sleep(3000);
			break;

		case 2:
			system("cls");
			printf("\n\t\t\t---------Punto muerto---------");
			printf("\n\t\t\tDigita el precio de venta al publico (pz): ");
			scanf_s("%lf",&Costo);
			printf("\n\t\t\tDigita tu costo fijo (luz, agua, etc): ");
			scanf_s("%lf",&Fijo);
			printf("\n\t\t\tDigita cuanto cuesta crear tu producto (pz): ");
			scanf_s("%lf",&Lineal);
			printf("\n\t\t\tDigita el costo por saturar (Desgaste acelerado y horas extra): ");
			scanf_s("%lf",&Cuadratico);
			puntoMuerto(Costo, Fijo, Lineal, Cuadratico);
			Sleep(3000);
			break;
		case 3:
			printf("\t\t\nGracias!");
			Sleep(3000);
			break;	
		
		default: printf("ERROR: %i no es una opcion en el menu", opc);
			Sleep(3000);
			break;

		}
	}	
}

void menu_programasvarios() {
	float x1, y1, x2, y2;
	int num;

	int opc = 0;
	while (opc != 4) {
		system("cls");
		printf("\n\t\t\tMenu");
		printf("\n\t1. Distancia entre dos puntos");
		printf("\n\t2. ¿Un numero es primo o no?");
		printf("\n\t3. Serie Armonica Alternada");
		printf("\n\t4. Serie Polinomica");
		printf("\n\t5. Desviacion Estandar");
		printf("\n\t6. Salir");
		printf("\n\tDigita tu opcion:");
		scanf_s("%i", &opc);

		switch (opc) {

		case 1:
			printf("\t\nDigita el primer punto (x1): ");
			scanf_s("%f", &x1);
			printf("\t\nDigita el segundo punto (y1): ");
			scanf_s("%f", &y1);
			printf("\t\nDigita el primer punto (x2): ");
			scanf_s("%f", &x2);
			printf("\t\nDigita el segundo punto (y2): ");
			scanf_s("%f", &y2);
			printf("\t\nLa distancia entre los dos puntos es: %.2f", distancia_puntos(x1, y1, x2, y2));
			Sleep(3000);
			break;

		case 2:
			printf("\t\nDigita un numero: ");
			scanf_s("%i", &num);
			es_primo(num);
			Sleep(3000);
			break;

		case 3:
			//menu_programa3();
			Sleep(3000);
			break;
		case 4:
			
		case 5:
			
		case 6:
			printf("\t\t\nGracias!");
			Sleep(3000);
			break;			
		
		default: printf("ERROR: %i no es una opcion en el menu", opc);
			Sleep(3000);
			break;

		}
	}	
}

void menu_sumatorias(){
int opc = 0;
long long n = 0;
    while (opc != 6) {
        system("cls");
        printf("\n\t\t\tMenu");
        printf("\n\t1. Aproximacion de PI");
        printf("\n\t2. Suma de los primero n numero naturales");
		printf("\n\t3. Suma de los cuadrados");
		printf("\n\t4. Serie Armonica");
        printf("\n\t5. Serie Geometrica");
		printf("\n\t6. Salir");
        printf("\n\tDigita tu opcion:");
        scanf_s("%i", &opc);

        switch (opc) {

        case 1:
			system("cls");
			printf("\t\n----Aproximacion de PI por la serie de Nilakantha----");
			printf("\t\nPI: %f", aproximacion_pi());
			Sleep(3000);
            break;

        case 2:
            system("cls");
			printf("\t\n----Suma de los primeros n numero naturales----");
			printf("\t\nDigita un numero natural: ");
			scanf_s("%i", &n);
			printf("\t\nSuma: %i", nNaturales(n));
			Sleep(3000);
            break;

        case 3:
            system("cls");
			printf("\t\n----Suma de los cuadros de los numeros naturales----");
			printf("\t\nDigita un numero natural: ");
			scanf_s("%i", &n);
			printf("\t\nSuma: %i", nCuadrados(n));
			Sleep(3000);
            break;
		case 4:
			system("cls");
			printf("\t\n----Serie Armonica----");
			printf("\t\nSuma: %f", serieArmonica());
			Sleep(3000);
			break;
			
		case 5: 
			system("cls");
			printf("\t\n----Serie Geometrica----");
			printf("\t\nDigita un numero natural: ");
			scanf_s("%i", &n);
			printf("\t\nSuma: %i", serieGeometrica(n));
			Sleep(3000);
            break;
		case 6: 
			printf("\t\t\nGracias!");
			Sleep(3000);
			break;
        
        default: printf("ERROR: %i no es una opcion en el menu", opc);
			Sleep(3000);
            break;

        }


    }

}

void menu() {
	int opc = 0;
    while (opc != 5) {
        system("cls");
        printf("\n\t\t\tMenu");
        printf("\n\t1. Figuras");
        printf("\n\t2. Aplicaciones de la Ecuacion Cuadratica");
		printf("\n\t3. Sumatorias");
		printf("\n\t4. Programas Varios");
        printf("\n\t5. Salir");
        printf("\n\tDigita tu opcion:");
        scanf_s("%i", &opc);

        switch (opc) {

        case 1:
			menu_figuras();
            break;

        case 2:
            menu_appecu();
            break;

        case 3:
            menu_sumatorias();
            break;
		case 4:
			menu_programasvarios();
			break;
			
		case 5: 
			printf("\t\t\nGracias!");
			Sleep(3000);
			break;	
        
        default: printf("ERROR: %i no es una opcion en el menu", opc);
			Sleep(3000);
            break;

        }


    }




}



