/** @file Cjt_Productos.hh
    @brief Especificación de la clase Cjt_Productos
*/

#ifndef CONJ_PRODUCTOS_HH
#define CONJ_PRODUCTOS_HH

#ifndef NO_DIAGRAM
#include <map>
using namespace std;
#endif

#include "Producto.hh"


/** @class Cjt_Productos
    @brief Facilita la gestión de un conjunto de productos (class. 'Producto')

    La clase tiene el propósito de gestionar un conjunto de productos reconocibles 
    por su identificador (id). Ésta permite añadir, escribir y realizar consultas varias 
    (volumen, peso, si existe, cuántos productos hay en el conjunto y el último id).

*/
class Cjt_Productos {

private:
    map<int, Producto> productos; //!< Map de los productos existentes relacionados a su identificador.

public:

    //# Constructores #//

    /** @brief Constructora por defecto.
            \pre <em>Cierto</em>
            \post El resultado es un Cjt_Productos con la estructura que se encarga
            de almacenar los productos vacia, sin elementos.
    */
    Cjt_Productos();

    //# Consultores #//

    /** @brief Consultora de un Producto con su id.
     *  @param id El identificador del producto.
            \pre <em>Cierto</em>, previamente se garantiza que el Producto existe en el conjunto.
            \post El resultado es un Producto al cual accedemos con el identificador.
    */
    Producto acceder_p(int id) const;

    /** @brief Consultora del peso de un producto del conjunto.
     *  @param id El identificador del producto.
            \pre <em>id</em> es un identificador válido de un producto.
            \post Se devuelve el peso del producto al cual accedemos con su identificador.
    */
    int consultar_peso(int id) const; 

    /** @brief Consultora del volumen de un producto del conjunto.
     *  @param id El identificador del producto.
            \pre <em>id</em> es un identificador válido de un producto.
            \post Se devuelve el peso del producto al cual accedemos con su identificador.
    */
    int consultar_vol(int id) const;  

    /** @brief Consultora de existencia de un producto en el conjunto.
     *  @param id El identificador del producto.
            \pre <em>Cierto</em>
            \post En caso de que no exista un producto con el identificador <em>id</em> en el 
            Cjt_Productos, se devuelve 'false'. En caso contrario, el producto sí existe y se devuelve 'true'.
    */
    bool existe(int id) const;

    /** @brief Consultora de la cantidad de productos diferentes en el conjunto.
            \pre <em>Cierto</em>
            \post Se devuelve el número de la cantidad de productos diferentes que dispone el 
            Cjt_Productos.
    */
    int consultar_num_prod() const; 

    /** @brief Consultora del identificador del último producto existente en el conjunto.
            \pre <em>Cierto</em>, el map no será vacio ya que se inicializa al princio.
            \post Se devuelve el identificador del último producto existente para saber desde dónde 
            partirán los productos que se quieran añadir al Cjt_Productos.
    */
    int ultimo_id(); 

    //# Modificadores #//

    /** @brief Modificadora que se encarga de añadir productos al conjunto.
     *  @param cantidad_p La cantidad de productos diferentes a añadir.
     *  @param id_valido El id (válido) del primer producto.
            \pre <em>Cierto</em>, se asegura que la <em>cantidad_p</em> > 0 y el <em>id</em> es válido.
            \post Se añade al Cjt_Productos un número <em>cantidad_p</em> de productos diferentes empezando por el <em>id_valido</em>, 
            y siguiendo con sus respectivos id correlativos al primero. De cada producto se lee el peso y volumen.
    */
    void agregar_productos(int cantidad_p, int id_valido);
    
   //# Lectura i escritura #//

    /** @brief Método que se encarga de escribir un producto seleccionado por su identificador 
        en el canal estándar de salida.
	 *  @param id El identificador del producto.
			\pre <em>Cierto</em>
			\post Si el producto no existe se escribe un mensaje de error. En caso contrario se 
            escribe el peso y volumen del producto.
	*/
    void escribir_producto(int id) const; 
    
};
#endif