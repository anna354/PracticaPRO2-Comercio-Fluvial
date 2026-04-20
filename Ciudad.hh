/** @file Ciudad.hh
    @brief Especificación de la clase Ciudad
*/

#ifndef _CIUDAD_HH
#define _CIUDAD_HH

#include "Cjt_Productos.hh" 
using namespace std;


/** @class Ciudad
    @brief Representa una ciudad con un inventario, que esta formado por una 
    serie de productos y la cantidad que dispone y necesita de determinado producto.

    La clase tiene el propósito de gestionar una ciudad. Ésta permite añadir, modificar, eliminar y consultar 
    un producto; realizar consultas de existencia y de datos de un producto, comerciar entre ciudades y
    operaciones de lectura y escritura.

*/
class Ciudad {

private:
    // (no es necesario guardar el id del producto como atributo ya que el map inventario tiene como llave ese nombre)
    map<int,pair<int,int>> inventario; //!< Map que almacena los productos de la ciudad, los que tienen y necesitan.
    int peso_total; //!< Peso total de todos los productos de la ciudad.
    int volumen_total; //!< Volumen total de todos los productos de la ciudad.

public:

    //# Constructores #//

    /** @brief Constructora por defecto.
            \pre <em>Cierto</em>
            \post El resultado es una Ciudad con la estructura que se encarga
            de almacenar los productos (inventario) vacia, sin elementos. Además del peso y volumen
            totales inicializados a 0.
    */
    Ciudad();

    //# Consultores #//

    /** @brief Consultora de existencia de un producto dentro del inventario de la ciudad.
     *  @param id_producto El identificador del producto.
            \pre <em>Cierto</em>
            \post En caso de que no exista el producto con el identificador <em>id_producto</em> en el 
            inventario, se devuelve false. En caso contrario, el producto sí existe y se devuelve true.
    */
    bool existe_prod(int id_producto) const;
    
    /** @brief Consultora de la cantidad que tiene la ciudad de un producto concreto.
     *  @param id_producto El identificador del producto.
            \pre <em>id_producto</em> existe en el inventario de la ciudad.
            \post Se devuelve la cantidad que tiene la ciudad del producto <em>id_producto</em>. 
    */
    int consultar_p_tienen(int id_producto) const;

    /** @brief Consultora de la cantidad que necesita la ciudad de un producto concreto.
     *  @param id_producto El identificador del producto.
            \pre <em>id_producto</em> existe en el inventario de la ciudad.
            \post Se devuelve la cantidad que necesita la ciudad del producto <em>id_producto</em>. 
    */
    int consultar_p_necesitan(int id_producto) const;

    //# Modificadores #//

    /** @brief Modificadora encargada de añadir un productos nuevo al inventario de una ciudad.
     *  @param id_producto El identificador del producto a añadir.
     *  @param tiene El identificador del producto a añadir.
     *  @param necesita El identificador del producto a añadir.
     *  @param c_p Un conjunto de productos.
            \pre <em>id_producto</em> existente en el Cjt_productos <em>c_p</em>.
            \post Se añade al inventario de la ciudad el producto y la cantidad que tiene y necesita de dicho producto.
            Además se actualizan los valores de peso y volumen totales, y se imprimen por el canal estándar de salida.
            El <em>c_p</em> es necesario para tener acceso al peso y volumen de los productos.		
    */
    void poner_producto(int id_producto,int tiene, int necesita, Cjt_Productos& c_p);
    
    /** @brief Modificadora encargada de cambiar la cantidad que el inventario tiene y necesita de un producto.
     *  @param id_producto El identificador del producto a modificar.
     *  @param tiene La cantidad nueva de productos que tendrán.
     *  @param necesita La cantidad nueva de productos que necesitarán.
     *  @param c_p Un conjunto de productos.
	 		\pre <em>id_producto</em> existe en el inventario de la ciudad.
			\post Con los nuevos valores que tendrá y necesitará la ciudad de un producto y se actualizan los 
            valores anteriores. Además se modifica el peso y volumen totales en función de estos nuevos valores, y se 
            imprimen por el canal estándar de salida. El <em>c_p</em> es necesario para tener acceso al peso y volumen de los productos.		
	*/
    void modificar_producto(int id_producto,int tiene, int necesita, Cjt_Productos& c_p);

    /** @brief Modificadora encargada de eliminar un producto del inventario de la ciudad.
     *  @param id_producto El identificador del producto a eliminar.
     *  @param c_p Un conjunto de productos.
	 		\pre <em>id_producto</em> existe en el inventario de la ciudad.
			\post Se elimina el producto con el identificador <em>id_producto</em> del inventario de la ciudad y
            se resta su aportación al peso y volumen totales. Se imprime el peso total y el volumen total por el canal estándar
            de salida. El <em>c_p</em> es necesario para tener acceso al peso y volumen de los productos.		
	*/
    void quitar_producto(int id_producto, Cjt_Productos& c_p);

    /** @brief Modificadora encargada de vaciar el inventario de la ciudad.
	 		\pre <em>Cierto</em>
			\post Se elimina todos los producto del inventario de la ciudad. Tambien se reinician los atributos peso y volumen totales debido a que
            ya no habrá productos, por tanto se reiniciarán a 0.		
	*/
    void reiniciar_inventario();
    
    //# COMERCIAR #//

    /** @brief Función que comercia entre dos ciudades diferentes.
     *  @param ciudad2 Una ciudad para comerciar.
     *  @param c_p Un conjunto de productos.
	 		\pre <em>ciudad2</em> tiene que ser diferente a la ciudad que se aplica el método.
			\post Una ciudad le da a la otra todos los productos que le sobren hasta alcanzar (si es posible)
            los que la otra necesite, y viceversa. Se actualizan los pesos y volumentes totales de las ciudades.
            El <em>c_p</em> es necesario para tener acceso al peso y volumen de los productos.		
	*/
    void comerciar(Ciudad& ciudad2, Cjt_Productos& c_p);

    //# Lectura i escritura #//

    /** @brief Lectura de un producto para inicializar el inventario de una ciudad.
     *  @param c_p Un conjunto de productos.
		 	\pre Esta disponible en el canal etándar de entrada la información del id del producto, y la cantidad 
            que tiene y necesita la ciudad.
			\post El parámetro implícito ha sido modificado de forma que la estructura que se encarga de almacenar los
            productos de la ciudad ha sido inicializada con el producto leído. El <em>c_p</em> es necesario para tener 
            acceso al peso y volumen de los productos.		
	*/
    void leer_inventario(Cjt_Productos& c_p);

    /** @brief Método que se encarga de escribir el peso y volumen total de una ciudad en el canal estándar de salida.
		 	\pre <em>Cierto</em>
			\post Se escribe el peso total y el volumen total de la ciudad en el canal estándar de salida.
	*/
    void escribir_pes_vol() const;

    /** @brief Método que se encarga de escribir el inventario de una ciudad en el canal estándar de salida.
     *  @param c_p Un conjunto de productos.
		 	\pre <em>Cierto</em>
			\post Se escriben los datos del parametro implícito en el canal estándar de salida. El id del producto,
            los que tiene y necesita, de todos los productos existentes en el inventario, finalmente, el peso y volumen totales.
	*/
    void escribir_ciudad(); 

};
#endif