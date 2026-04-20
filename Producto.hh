/** @file Producto.hh
    @brief Especificación de la clase Producto
*/

#ifndef _PRODUCTO_HH
#define _PRODUCTO_HH

#ifndef NO_DIAGRAM
#include <iostream>   
using namespace std;
#endif

/** @class Producto
    @brief Representa un producto con atributos peso y volumen.

*/
class Producto {

private:
    int peso; //!< Peso del producto.
    int volumen; //!< Volumen del producto.

public:

    //# Constructoras #//

    /** @brief Constructora por defecto.
            \pre <em>Cierto</em>
            \post El resultado es un producto con peso y volumen a 0.
    */
    Producto();

    /** @brief Constructor con valores concretos.
     *  @param peso El peso del producto.
     *  @param volumen El volumen del producto.
            \pre <em>Cierto</em>
            \post El resultado es un producto con peso <em>peso</em> y volumen <em>volumen<em/>.
    */
    Producto(int pes, int vol);

    //# Consultores #//

    /** @brief Consultora del peso del producto.
     *  @return El peso del producto.
            \pre <em>Cierto</em>
            \post Se devuelve el peso del producto.
    */
    int consultar_peso() const; 

    /** @brief Consultora del volumen del producto.
     *  @return El volumen del producto.
            \pre <em>Cierto</em>
            \post Se devuelve el peso del producto.
    */
    int consultar_vol() const;  

    //# Modificadores #//

    //# Lectura i escriptura #//

    /** @brief Operación de lectura.
			\pre Esta disponible en el canal etándar de entrada la información del peso y volumen 
            del producto.
			\post Los parámetros implícitos de peso y volumen del producto se actualizan con los valores proporcionados.
    */
    void leer();

    /** @brief Operación de escritura.
			\pre <em>Cierto</em>
			\post Se escriben los atributos del parámetro implícito en el canal estándar de salida.
	*/
    void escribir() const; 
   
};
#endif