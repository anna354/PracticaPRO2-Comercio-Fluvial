
/** 
 * @file Generador.cc
 * @brief Generador de inputs segun las condiciones especificadas 
 * 
 * @details
 * Se empieza por leer cuántos productos diferentes hay, seguido de sus pesos y volúmenes respectivos. Después, se lee la estructura de la cuenca. 
 * Luego vienen los datos del barco, especificando qué producto quiere comprar y en qué cantidad, así como qué producto quiere vender y en qué cantidad. 
 * Estos datos iniciales están libres de errores.
 * A partir de aquí, las acciones posibles son:
 *      - leer_rio o lr: Se leerán los identificadores de las ciudades indicando la estructura de la cuenca.
 *      - leer_inventario o li: Se leerá el identificador de una ciudad junto con la cantidad de elementos del inventario y para cada uno de ellos se leerá el identificador del producto, cuántas unidades tiene la ciudad y cuántas necesita.
 *      - leer_inventarios o ls: Se leerán los inventarios de ciudades del río.
 *      - modificar_barco o mb: Se leerá el identificador del producto que se quiere comprar y la cantidad, y el identificador del producto que se quiere vender y la cantidad.
 *      - escribir_barco o eb: Se escriben los cuatro valores mencionados en la operación 4 y los viajes realizados en la cuenca actual, en orden cronológico.
 *      - consultar_num o cn: Escribe cuántos productos diferentes hay.
 *      - agregar_productos o ap: Se lee el número de productos nuevos, sus pesos y volúmenes respectivos.
 *      - escribir_producto o ep: Se lee el identificador de un producto y se escribe su peso y volumen si existe.
 *      - escribir_ciudad o ec: Se lee el identificador de una ciudad y se escribe su inventario, peso y volumen total de los productos almacenados.
 *      - poner_prod o pp: Se lee el identificador de una ciudad, de un producto y las unidades que tiene y que quiere.
 *      - modificar_prod o mp: Se lee el identificador de una ciudad, de un producto y las unidades que tienen y que quiere.
 *      - quitar_prod o qp: Se lee el identificador de una ciudad y de un producto y se quitan los datos de este producto en la ciudad.
 *      - consultar_prod o cp: Se lee el identificador de una ciudad y de un producto y se escribe cuántas unidades de ese producto tiene y quiere la ciudad. 
 *      - comerciar o co: Se leerán los identificadores de dos ciudades y comercian entre ellas si son diferentes.
 *      - redistribuir o re: No se leen datos. La ciudad de la desembocadura comercia con sus ciudades río arriba.
 *      - hacer_viaje o hv: No se leen datos. El barco busca la ruta a partir de la desembocadura que le permita comprar y vender el mayor número posible de productos y realiza el viaje.
 *      - fin. Acaba la ejecución.
 */

#ifndef NO_DIAGRAM  
#include <iostream>
#include <random>
#include <fstream>
using namespace std;
#endif

/**
 * @brief Crea recursivamente la estructura de un árbol de ciudades en el archivo de salida.
 * 
 * @param file El archivo de salida donde se escribe la estructura del árbol.
 * @param gen El generador de números aleatorios.
 * @param j Variable que almacena el identificador de la ciudad actual.
 */
void createTree(ofstream& file, mt19937& gen, int& j) {
    int r = uniform_int_distribution<int>(0, 2)(gen);
    bool randomBool = r == 2;

    file << 'c' << j << endl;
    if (randomBool) {
        ++j;
        createTree(file, gen, j);
        ++j;
        createTree(file, gen, j);
    } else {
        file << '#' << endl << '#' << endl;
    }
}

/**
 * @brief Genera comandos aleatorios y los escribe en el archivo de salida.
 * 
 * @param file El archivo de salida donde se escriben los comandos.
 * @param gen El generador de números aleatorios.
 * @param i El número del comando a generar.
 * @param nummaxciudades El número máximo de ciudades.
 * @param numproductos El número de productos disponibles.
 */
void comandos(ofstream& file, mt19937& gen, int i, int& nummaxciudades, int& numproductos) {
    uniform_int_distribution<int> distrib(1, 20);

    if (i == 1) {
        file << "lr" << endl;
        nummaxciudades = 0;
        createTree(file, gen, nummaxciudades);
    } else if (i == 2) {
        file << "li" << endl;
        uniform_int_distribution<int> ciudadDist(1, nummaxciudades + 20);
        int f = ciudadDist(gen);
        string name = "c" + to_string(f);
        file << name << endl;
        uniform_int_distribution<int> productosDist(1, numproductos);
        int s = productosDist(gen);
        file << s << endl;
        for (int k = 0; k < s; ++k) {
            int a = distrib(gen), b = distrib(gen);
            file << k + 1 << ' ' << a << ' ' << b << endl;
        }
    } else if (i == 3) {
        file << "ls" << endl;
        uniform_int_distribution<int> ciudadDist(0, nummaxciudades);
        uniform_int_distribution<int> prodDist(1, numproductos);
        
        while (nummaxciudades >= 1) {
            int r = uniform_int_distribution<int>(1, nummaxciudades - 1)(gen);
            if(r == 1) break;
            int f = ciudadDist(gen);
            string name = "c" + to_string(f);
            file << name << endl;
            int s = prodDist(gen);
            file << s << endl;
            for (int k = 0; k < s; ++k) {
                int a = distrib(gen), b = distrib(gen);
                file << k + 1 << ' ' << a << ' ' << b << endl;
            }
        }
        file << "#" << endl;
    } else if (i == 4) {
        file << "mb" << endl;
        uniform_int_distribution<int> prodDist(1, numproductos + 5);
        int prodCId = prodDist(gen);
        int prodCC = distrib(gen);

        int prodVId = prodDist(gen);
        int prodVC = distrib(gen);
        file << prodCId << ' ' << prodCC << ' ' << prodVId << ' ' << prodVC << endl;
    } else if (i == 5) {
        file << "eb" << endl;
    } else if (i == 6) {
        file << "cn" << endl;
    } else if (i == 7) {
        file << "ap" << endl;
        uniform_int_distribution<int> diffprod(1, 5);
        numproductos = diffprod(gen);
        file << numproductos << endl;
        for (int i = 0; i < numproductos; ++i) {
            int p = diffprod(gen), v = diffprod(gen);
            file << p << ' ' << v << endl;
        }
    } else if (i == 8) {
        file << "ep" << endl;
        uniform_int_distribution<int> diffprod(1, numproductos + 5);
        file << diffprod(gen) << endl;
    } else if (i == 9) {
        file << "ec" << endl;
        int r = uniform_int_distribution<int>(1, nummaxciudades + 5)(gen);
        string name = "c" + to_string(r);
        file << name << endl;
    } else if (i == 10) {
        file << "pp" << endl;
        int r = uniform_int_distribution<int>(1, nummaxciudades + 5)(gen);
        string name = "c" + to_string(r);
        file << name << endl;
        int id = uniform_int_distribution<> (1, numproductos + 5)(gen);
        int a = distrib(gen), b = distrib(gen);
        file << id << ' ' << a << ' ' << b << endl;

    } else if (i == 11) {
        file << "mp" << endl;
        int r = uniform_int_distribution<int>(1, nummaxciudades + 5)(gen);
        string name = "c" + to_string(r);
        file << name << endl;
        int id = uniform_int_distribution<int> (1, numproductos + 5)(gen);
        int a = distrib(gen), b = distrib(gen);
        file << id << ' ' << a << ' ' << b << endl;
    } else if (i == 12) {
        file << "qp" << endl;
        int r = uniform_int_distribution<int>(1, nummaxciudades + 5)(gen);
        string name = "c" + to_string(r);
        file << name << endl;
        int id = uniform_int_distribution<int> (1, numproductos + 5)(gen);
        file << id << endl;
    } else if (i == 13) {
        file << "cp" << endl;
        int r = uniform_int_distribution<int>(1, nummaxciudades + 5)(gen);
        string name = "c" + to_string(r);
        file << name << endl;
        int id = uniform_int_distribution<int> (1, numproductos + 5)(gen);
        file << id << endl;
    } else if (i == 14) {
        file << "co" << endl;
        int a = uniform_int_distribution<int>(1, nummaxciudades + 5)(gen);
        string nameA = "c" + to_string(a);
        int b = uniform_int_distribution<int>(1, nummaxciudades + 5)(gen);
        string nameB = "c" + to_string(b);
        file << nameA << ' ' <<  nameB << endl;
    } else if (i == 15) {
        file << "re" << endl;
    } else if (i == 16) {
        file << "hv" << endl;
    } else {
        file << "fin" << endl;
    }
}

/**
 * @brief Función principal que genera los archivos de entrada según el número especificado.
 * 
 * @return int 
 */
int main() {
    cout << "Cantidad de archivos a generar: " << endl;
    int n;
    cin >> n;
    for (int k = 0; k < n; ++k) {
        string name = "i" + to_string(k) + ".inp";

        ofstream file(name);
        if (!file) {
            cerr << "No se pudo abrir el archivo " << name << " para escritura." << endl;
            return 1;
        }

        random_device rd;
        mt19937 gen(rd());

        uniform_int_distribution<> distrib(1, 5);
        int randomnumber = distrib(gen);
        ++randomnumber;

        file << randomnumber << endl;
        // Para la lista de productos
        for (int i = 0; i < randomnumber; ++i) {
            int p = distrib(gen), v = distrib(gen);
            file << p << ' ' << v << endl;
        }

        // Árbol de ciudades
        int j = 0;
        createTree(file, gen, j);

        uniform_int_distribution<> cantidades(1, 20);
        uniform_int_distribution<> productosdiferentes(1, randomnumber);
        // Barco inicial
        int prodCId = productosdiferentes(gen);
        int prodCC = cantidades(gen);
        int prodVId;
        int prodVC;
        while(true) {
            prodVId = productosdiferentes(gen);
            prodVC = cantidades(gen);
            if(prodVId != prodCId) break;
        }
        file << prodCId << ' ' << prodCC << ' ' << prodVId << ' ' << prodVC << endl;

        uniform_int_distribution<> rangoComandos(1, 17);

        bool finish = false;
        while (!finish) {
            int l = rangoComandos(gen);
            finish = (l == 17);
            comandos(file, gen, l, j, randomnumber);
        }

        file.close();
    }

    return 0;
}