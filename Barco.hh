/** @file Barco.hh
    @brief Especificación de la clase Barco
*/

#ifndef _BARCO_HH
#define _BARCO_HH

#ifndef NO_DIAGRAM
#include <list>
using namespace std;
#endif
#include "Cjt_Productos.hh" 


/** @class Barco
    @brief Representa un barco con un producto a comprar y otro a vender, y una lista de las últimas ciudades que ha
    visitado en cada viaje realizado.
    
    La clase tiene el propósito de gestionar un barco. Ésta permite consultar los productos a comprar y a vender (y su cantidad),
    añadir viajes, modificar sus valores además de operaciones de lectura y escritura.
    
*/
class Barco {

private:
    pair<int, int> p_comprar; //!< Un par de enteros que almacena el id del producto a comprar y la cantidad.
    pair<int, int> p_vender;  //!< Un par de enteros que almacena el id del producto a vender y la cantidad.
    list<string> viajes;  //!< Lista con las últimas ciudades vistadas de cada viaje, en orden cronológico.

public:

    //# Constructores //

    /** @brief Constructora por defecto.
            \pre <em>Cierto</em>
            \post El resultado es un barco sin productos a comprar y vender, y con la estructura que almacena las últimas ciudades de la ruta escogida 
            al viajar vacía, sin elementos.  
    */
    Barco();  

    //# Consultores #//

    /** @brief Consultora del par de productos que compra el barco(id, cantidad).
	 		\pre <em>Cierto</em>
			\post Se devuelve un par con el id de un producto que quiere comprar el barco y la cantidad.
    */
    pair<int,int> consultar_comprar() const;
    
    /** @brief Consultora del par de productos que vende el barco (id, cantidad).
	 		\pre <em>Cierto</em>
			\post Se devuelve un par con el id de un producto que quiere vender el barco y la cantidad.
    */
    pair<int,int> consultar_vender() const;
    
    //# Modificadores #//

    /** @brief Modificadora encargada de reiniciar los viajes realizados en una cuenca. 
	 		\pre <em>Cierto</em>
			\post Se vacia la estructura encargada de almacenar las últimas ciudades visitadas en cada viaje.
    */
    void reiniciar();

   /** @brief Modificadora encargada de añadir una ciudad al barco después de un viaje realizado en el rio. 
    *   @param s El id de la ciudad a añadir a los viajes del barco.
	 		\pre <em>Cierto</em>
			\post Se añade a la estructura encargada de almacenar las últimas ciudades visitadas en cada viaje, una ciudad.
    */
    void agregar_viaje(string s);

    /** @brief Modificadora encargada de cambiar los productos del barco a vender y comprar y sus cantidades.
     *  @param c_p Un conjunto de productos.
	 		\pre Esta disponible en el canal etándar de entrada la información de los id de los producto, y las cantidades. Pueden existir 
            o no en el conjunto.
			\post Se comprueba que los productos existan en el conjunto <em>c_p</em> y que no sean el mismo. Si todo es correcto se
            actualizan los p.i del barco con los valores proporcionados, los nuevos productos a comprar y vender con sus respectivas cantidades. 
            El <em>c_p</em> es necesario para saber si el producto existe.
    */
    void modificar_barco(Cjt_Productos& c_p); 

    //# Lectura i escritura #//

    /** @brief Lectura de los parametros implicitos para inicializar el barco.
		 	\pre Esta disponible en el canal estándar de entrada la información de un identificador de un producto, y la cantidad 
            que quiere comprar, y un segundo id de un producto con la cantidad que quiere vender.
			\post El parámetro implícito ha sido modificado de forma que se inicializa con los valores leídos. 
	*/
    void leer_barco();
   
    /** @brief Método que se encarga de escribir los atributos del barco en el canal estándar de salida.
			\pre <em>Cierto</em>
			\post Se encarga de imprimir por el canal estándar de salida el id del producto a comprar y la cantidad, id del producto 
            a vender y la cantidad, y las últimas ciudades visitadas de cada viaje.
	*/
   void escribir(); 

};
#endif