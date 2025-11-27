# Wireworld

Wireworld es un modelo de autómatas celulares propuesto por Brian Silverman. En este modelo somos capaces de representar un mundo hecho de cables en el que viajen nuestros electrones según una serie de reglas.

Existen 4 estados posibles:

1. Empty (vacío);
2. Electron-Head (acabeza del electrón o parte positiva)
3. Electron-Tail (cola del electrón o parte negativa)
4. Conductor (cable o medio por el que viajan los electrones)

Como en otros ejemplos de autómatas celular, tendremos un estado inicial `S` y vamos a generar un estado `S + 1` en intervalos de generación llamados "gens" o "ticks". Cada generación sigue las siguientes reglas de transformación de estados:

* Empty → Empty
* Electron-Head → Electron-Tail
* Electron-Tail → Conductor
* Conductor → Electron-Head si exactamente uno o dos de las celulas vecinas tienen el estado Electron-Head, caso contrario se mantiene el estado Conductor.

## References

* [Wireworld - Wikipedia](https://en.wikipedia.org/wiki/Wireworld)

