<p  align="center">
  <img  width="200"  src="https://www.fciencias.unam.mx/sites/default/files/logoFC_2.png"  alt="">  <br>Compiladores  2027-1 <br>
  Práctica 3: Analizador sintáctico de descenso predictivo <br> Profesora: Ariel Adara Mercado Martínez
</p>

# Análisis sintáctico descendente predictivo

## Objetivo:
Que el alumno conozca e implemente los principios del análisis sintáctico descendente predictivo, aplicando la construcción de los conjuntos FIRST y FOLLOW, así como la tabla de análisis sintáctico predictivo, para construir un analizador sintáctico LL(1) que, junto con el analizador léxico desarrollado con Flex, permita reconocer programas válidos del lenguaje C_1.


### Estructura del directorio
```c++
p4
├── README.md
└── src //carpeta de código
    ├── prueba //archivo para I/O test
    ├── lib //carpeta para bibliotecas
    │   └── FlexLexer.h //archivo de cabecera (ignorar)
    ├── Makefile //archivo de reglas de compilación
    ├── main.cpp //contiene la función principal del programa
    ├── Production.cpp //archivo para la clase producción
    ├── lexer.ll //archivo de Flex para generación de `scanner`
    ├── Symbol.cpp //archivo para la clase de símbolo
    ├── Grammar.cpp //archivo para la clase de gramática
    ├── ParserLL.cpp //archivo para parser LL(1)
    └── headers //carpeta de archivos de código
        ├── Lexer.hpp //archivo de cabecera para el scanner
        ├── Symbol.h //archivo de cabecera de símbolo
        ├── Production.h //archivo de cabecera de producción
        ├── Symbols.hpp //archivo de cabecera definición de los conjuntos N y Σ
        ├── Grammar.h //archivo de cabecera de gramática
        └── ParserLL.hpp //archivo de cabecera del parser LL(1)

```

### Uso

#### Compilacion

```bash
$ cd src/
$ make
```

#### Ejecucion

```bash
$ ./compiler prueba
```

#### Ejercicios
Para la gramática G = ( N, Σ, P, S), descrita por las siguientes producciones: 
> P = {
>> programa → declaraciones sentencias <br>
>> declaraciones → declaraciones declaracion | declaracion <br>
>> declaracion → tipo lista-var **;** <br>
>> tipo → **int** | **float** <br>
>> lista_var → lista_var **,** _**identificador**_ | _**identificador**_ <br>
>> sentencias → sentencias sentencia | sentencia <br>
>> sentencia → _**identificador**_ **=** expresion **;** | **if** **(** expresion **)** sentencias **else** sentencias | **while** **(** expresión **)** sentencias <br>
>> expresion → expresion **+** expresion | expresion **-** expresion | expresion __\*__ expresion | expresion **/** expresión | _**identificador**_ | **_numero_** <br>
>> expresion → **(** expresion **)** <br>
}


1. Determinar en un archivo Readme, en formato Markdown (.md) o LaTeX (.tex) - con su respectivo PDF, para este último - , los conjuntos _N_, _Σ_ y el símbolo inicial _S_.  (0.5 pts.) <br>

    > _N_ = {programa, declaraciones, declaracion, tipo, lista_var, sentencias, sentencia, expresion}
    > _Σ_ = {**;**, **int**, **float**, **,**, _**identificador**_, **=**, **if**, **(**, **)**, **else**, **while**, **+**, **-**, __\*__, **/**, _**numero**_}
    > _S_ = programa


    a. Mostrar en el archivo el proceso de eliminación de ambigüedad o justificar, en caso de no ser necesario. (0.25 pts.) <br>

    Como es la misma gramática que la de la práctica 2, simplemente copiamos los conjuntos resultantes del punto 2, la cual quitaba ambigüedades a la regla de producción _expresion_.<br>

    Existe ambiguedad en la regla de producción _expresion_ ya que se puede producir la misma cadena de dos árboles de derivación distintos

    Ejemplo:
    **Cadena:** id + id * id

    Derivacion 1 (partiendo de _expresion **+** expresion_)
    expresion 
    => expresion **+** expresion 
    => _**identificador**_ **+** expresion 
    => _**identificador**_ **+** expresion __\*__ expresion 
    => _**identificador**_ **+** _**identificador**_ __\*__ expresion 
    => _**identificador**_ **+** _**identificador**_ __\*__ _**identificador**_

    Derivacion 2 (partiendo de _expresion __\*__ expresion_)
    expresion 
    => expresion __\*__ expresion 
    => expresion **+** expresion __\*__ expresion 
    => _**identificador**_ **+** expresion __\*__ expresion 
    => _**identificador**_ **+** _**identificador**_ __\*__ expresion 
    => _**identificador**_ **+** _**identificador**_ __\*__ _**identificador**_

    Eliminamos la ambiguedad en la regla de producción _expresion_:

    Operadores de mayor a menor precedencia: id, numero y ( ); luego * y /; luego + y -

    nuevas producciones:
    >E → E **+** T | E **-** T | T 
    >T → T __\*__ F | T **\/** F | F
    >F → _**identificador**_ | **_numero_** | **(** E **)**

    De esta forma, la cadena id + id * id solo puede derivarse de una manera, eliminando la ambiguedad.

    Por otro lado, la regla de producción _sentencia_ también es ambigua, porque no queda claro dónde termina el cuerpo de un `while` o de un `else`.

    El cuerpo de un `while` (y el de un `else`) es `sentencias`, y detrás de ese cuerpo pueden venir más sentencias. Esto hace que no se sepa dónde termina el cuerpo.
 
    **Cadena:** `while ( id ) id = num ; id = num ;`
    
    Derivación 1 (el cuerpo del while es solo `id = num ;`, la segunda sentencia va después):
    
    sentencias
    => sentencias sentencia
    => sentencia sentencia
    => **while** **(** expresion **)** sentencias sentencia
    => **while** **(** expresion **)** sentencia sentencia
    => ... => **while** **(** _**identificador**_ **)** _**identificador**_ **=** _**numero**_ **;** _**identificador**_ **=** _**numero**_ **;**
    
    Derivación 2 (el cuerpo del while es `id = num ; id = num ;`):
    
    sentencias
    => sentencia
    => **while** **(** expresion **)** sentencias
    => **while** **(** expresion **)** sentencias sentencia
    => **while** **(** expresion **)** sentencia sentencia
    => ... => **while** **(** _**identificador**_ **)** _**identificador**_ **=** _**numero**_ **;** _**identificador**_ **=** _**numero**_ **;**
    
    La cadena tiene dos árboles distintos, por lo tanto la gramática es ambigua.
    
    Separamos las sentencias en dos tipos:
    
    - `asignacion`: sentencia simple, que se puede seguir de más sentencias.
    - `sentencia_final`: `if`/`while`, que solo puede aparecer como la última sentencia de su lista.

    Así, el cuerpo de un `while` o `else` siempre abarca todas las sentencias que le siguen en su lista, y la segunda derivación es la única posible. Se conservan los cuerpos con varias sentencias. Por ejemplo, `if (a) a = 1; a = 2; else a = 3;` sigue siendo válido: el cuerpo del `if` es `asignacion asignacion` y el del `else` es `asignacion`.
    
    > sentencias → asignacion sentencias | asignacion | sentencia_final <br>
    > asignacion → _**identificador**_ **=** E **;** <br>
    > sentencia_final → **if** **(** E **)** sentencias **else** sentencias | **while** **(** E **)** sentencias
    
    El `if` no presenta el problema del "else colgante", porque cada `if` exige su propio `else`.
    
    ##### Gramática sin ambigüedad
    
    > P = {
    >> programa → declaraciones sentencias <br>
    >> declaraciones → declaraciones declaracion | declaracion <br>
    >> declaracion → tipo lista_var **;** <br>
    >> tipo → **int** | **float** <br>
    >> lista_var → lista_var **,** _**identificador**_ | _**identificador**_ <br>
    >> sentencias → asignacion sentencias | asignacion | sentencia_final <br>
    >> asignacion → _**identificador**_ **=** E **;** <br>
    >> sentencia_final → **if** **(** E **)** sentencias **else** sentencias | **while** **(** E **)** sentencias <br>
    >> E → E **+** T | E **-** T | T <br>
    >> T → T __\*__ F | T **/** F | F <br>
    >> F → _**identificador**_ | _**numero**_ | **(** E **)** <br>
    > }
    
    > _N_ = {programa, declaraciones, declaracion, tipo, lista_var, sentencias, asignacion, sentencia_final, E, T, F}
    
    _Σ_ y _S_ no cambian.
    
    ---


    b. Mostrar en el archivo el proceso de eliminación de la recursividad izquierda o justificar, en caso de no ser necesario. (0.25 pts.) <br>

    Tomamos lo que hicimos en la práctica 2, punto 3, para eliminar la recursividad izquierda de las reglas de producción _E_ y _T_.

    Tienen recursividad izquierda directa:
    
    > declaraciones → declaraciones declaracion | declaracion 
    > lista_var → lista_var **,** _**identificador**_ | _**identificador**_ 
    > E → E **+** T | E **-** T | T 
    > T → T __\*__ F | T **/** F | F
    
    
    Regla: si A → Aα₁ | … | Aαₙ | β₁ | … | βₘ, entonces A → β₁A' | … | βₘA' y A' → α₁A' | … | αₙA' | ε.
    
    > declaraciones → declaracion declaraciones' 
    > declaraciones' → declaracion declaraciones' | ε <br>
    > lista_var → _**identificador**_ lista_var' 
    > lista_var' → **,** _**identificador**_ lista_var' | ε <br>
    > E → T E' 
    > E' → **+** T E' | **-** T E' | ε <br>
    > T → F T' 
    > T' → __\*__ F T' | **/** F T' | ε


    ---
    c. Mostrar en el archivo el proceso de factorización izquierda o justificar, en caso de no ser necesario. (0.25 pts.) <br>

    Ahora si existe factorización, en la regla de _sentencia_:

    Las alternativas de `sentencias` comparten el prefijo `asignacion`:
 
    > sentencias → asignacion sentencias | asignacion | sentencia_final
    
    Se factoriza con A → αβ₁ | αβ₂ ⟹ A → αA' y A' → β₁ | β₂, donde β₁ = `sentencias` y β₂ = ε:
    
    > sentencias → asignacion sentencias' | sentencia_final <br>
    > sentencias' → sentencias | ε
    
    Las demás producciones no comparten prefijo entre sus alternativas (`tipo`, `sentencia_final`, `F`, `declaraciones'`, `lista_var'`, `E'`, `T'`), así que no necesitan factorización.


    ---
    d. Mostrar en el archivo los nuevos conjuntos _N'_ y _P'_, que definen _G'_. (0.25 pts.) <br>

    > _N'_ = {programa, declaraciones, declaraciones', declaracion, tipo, lista_var, lista_var', sentencias, sentencias', asignacion, sentencia_final, E, E', T, T', F}
    
    > _P'_ = {
    >> programa → declaraciones sentencias <br>
    >> declaraciones → declaracion declaraciones' <br>
    >> declaraciones' → declaracion declaraciones' | ε <br>
    >> declaracion → tipo lista_var **;** <br>
    >> tipo → **int** | **float** <br>
    >> lista_var → _**identificador**_ lista_var' <br>
    >> lista_var' → **,** _**identificador**_ lista_var' | ε <br>
    >> sentencias → asignacion sentencias' | sentencia_final <br>
    >> sentencias' → sentencias | ε <br>
    >> asignacion → _**identificador**_ **=** E **;** <br>
    >> sentencia_final → **if** **(** E **)** sentencias **else** sentencias | **while** **(** E **)** sentencias <br>
    >> E → T E' <br>
    >> E' → **+** T E' | **-** T E' | ε <br>
    >> T → F T' <br>
    >> T' → __\*__ F T' | **/** F T' | ε <br>
    >> F → _**identificador**_ | _**numero**_ | **(** E **)** <br>
    > }
    
    _Σ_ y _S_ se mantienen: _Σ_ = {**;**, **int**, **float**, **,**, _**identificador**_, **=**, **if**, **(**, **)**, **else**, **while**, **+**, **-**, __\*__, **/**, _**numero**_}, _S_ = programa.

2. Mostrar en el archivo la construcción de los conjuntos FIRST de la gramática _G'_. (1 pt.)

**Reglas usadas:**
 
1. Si X es terminal, FIRST(X) = {X}.
2. Si X → ε, se agrega ε a FIRST(X).
3. Si X → Y1Y2…Yn, se agrega FIRST(Y1) − {ε} a FIRST(X). Si Y1 es anulable (ε ∈ FIRST(Y1)), se agrega también FIRST(Y2) − {ε}, y así sucesivamente. Si todos los Yi son anulables, se agrega ε.

**Construcción:**
 
FIRST(tipo) = FIRST(**int**) ∪ FIRST(**float**) = {**int**, **float**} <br>
FIRST(declaracion) = FIRST(tipo lista_var **;**) = FIRST(tipo) = {**int**, **float**} <br>
FIRST(declaraciones') = FIRST(declaracion declaraciones') ∪ FIRST(ε) = {**int**, **float**, ε} <br>
FIRST(declaraciones) = FIRST(declaracion declaraciones') = FIRST(declaracion) = {**int**, **float**} <br>
FIRST(lista_var) = FIRST(_**identificador**_ lista_var') = {_**identificador**_} <br>
FIRST(lista_var') = FIRST(**,** _**identificador**_ lista_var') ∪ FIRST(ε) = {**,**, ε} <br>
FIRST(asignacion) = FIRST(_**identificador**_ **=** E **;**) = {_**identificador**_} <br>
FIRST(sentencia_final) = FIRST(**if** **(** E **)** sentencias **else** sentencias) ∪ FIRST(**while** **(** E **)** sentencias) = {**if**, **while**} <br>
FIRST(sentencias) = FIRST(asignacion sentencias') ∪ FIRST(sentencia_final) = FIRST(asignacion) ∪ FIRST(sentencia_final) = {_**identificador**_, **if**, **while**} <br>
FIRST(sentencias') = FIRST(sentencias) ∪ FIRST(ε) = {_**identificador**_, **if**, **while**, ε} <br>
FIRST(F) = FIRST(_**identificador**_) ∪ FIRST(_**numero**_) ∪ FIRST(**(** E **)**) = {_**identificador**_, _**numero**_, **(**} <br>
FIRST(T') = FIRST(__\*__ F T') ∪ FIRST(**/** F T') ∪ FIRST(ε) = {__\*__, **/**, ε} <br>
FIRST(T) = FIRST(F T') = FIRST(F) = {_**identificador**_, _**numero**_, **(**} <br>
FIRST(E') = FIRST(**+** T E') ∪ FIRST(**-** T E') ∪ FIRST(ε) = {**+**, **-**, ε} <br>
FIRST(E) = FIRST(T E') = FIRST(T) = {_**identificador**_, _**numero**_, **(**} <br>
FIRST(programa) = FIRST(declaraciones sentencias) = FIRST(declaraciones) = {**int**, **float**} <br>
 
**Resumen:**
 
| No terminal | FIRST |
|---|---|
| programa | {**int**, **float**} |
| declaraciones | {**int**, **float**} |
| declaraciones' | {**int**, **float**, ε} |
| declaracion | {**int**, **float**} |
| tipo | {**int**, **float**} |
| lista_var | {_**identificador**_} |
| lista_var' | {**,**, ε} |
| sentencias | {_**identificador**_, **if**, **while**} |
| sentencias' | {_**identificador**_, **if**, **while**, ε} |
| asignacion | {_**identificador**_} |
| sentencia_final | {**if**, **while**} |
| E | {_**identificador**_, _**numero**_, **(**} |
| E' | {**+**, **-**, ε} |
| T | {_**identificador**_, _**numero**_, **(**} |
| T' | {__\*__, **/**, ε} |
| F | {_**identificador**_, _**numero**_, **(**} |
 


3. Mostrar en el archivo la construcción de los conjuntos FOLLOW de la gramática _G'_. (1 pt.)

**Reglas usadas:**
 
1. \$ ∈ FOLLOW(S), donde S es el símbolo inicial.
2. Si A → αBβ, se agrega FIRST(β) − {ε} a FOLLOW(B).
3. Si A → αB, o A → αBβ con ε ∈ FIRST(β), se agrega FOLLOW(A) a FOLLOW(B).

**Construcción**:
 
FOLLOW(programa) = {\$} 
 
FOLLOW(declaraciones) = FIRST(sentencias) = {_**identificador**_, **if**, **while**} 
por: _programa → declaraciones sentencias_ <br>
 
FOLLOW(declaraciones') = FOLLOW(declaraciones) = {_**identificador**_, **if**, **while**} 
por: _declaraciones → declaracion declaraciones'_ <br>

FOLLOW(declaracion) = (FIRST(declaraciones') − {ε}) ∪ FOLLOW(declaraciones) ∪ FOLLOW(declaraciones') = {**int**, **float**, _**identificador**_, **if**, **while**} 
por: _declaraciones → declaracion declaraciones'_ y _declaraciones' → declaracion declaraciones'_
 
FOLLOW(tipo) = FIRST(lista_var) = {_**identificador**_} 
por: _declaracion → tipo lista_var **;**_ <br>
 
FOLLOW(lista_var) = FIRST(**;**) = {**;**} 
por: _declaracion → tipo lista_var **;**_ <br>
 
FOLLOW(lista_var') = FOLLOW(lista_var) = {**;**} 
por: _lista_var → identificador lista_var'_ y _lista_var' → **,** identificador lista_var'_ (`lista_var'` queda al final) <br>
 
FOLLOW(sentencias) = FOLLOW(programa) ∪ FIRST(**else**) ∪ FOLLOW(sentencias') ∪ FOLLOW(sentencia_final) = {\$, **else**} 
- \$ viene de FOLLOW(programa), por: _programa → declaraciones sentencias_ 
- **else** viene de FIRST(**else**), por _sentencia_final → **if** **(** E **)** sentencias **else** sentencias_ (primer `sentencias`) 
- FOLLOW(sentencias') y FOLLOW(sentencia_final) se incluyen por _sentencias' → sentencias_ y _sentencias → sentencia_final_
 
FOLLOW(sentencias') = FOLLOW(sentencias) = {\$, **else**} 
por: _sentencias → asignacion sentencias'_ <br>
 
FOLLOW(sentencia_final) = FOLLOW(sentencias) = {\$, **else**}
por: _sentencias → sentencia_final_ <br>
 
FOLLOW(asignacion) = (FIRST(sentencias') − {ε}) ∪ FOLLOW(sentencias) = {_**identificador**_, **if**, **while**, \$, **else**}
por: _sentencias → asignacion sentencias'_; como `sentencias'` es anulable, se agrega FOLLOW(sentencias) <br>
 
FOLLOW(E) = FIRST(**)**) ∪ FIRST(**;**) = {**)**, **;**}
por: _sentencia_final → **if** **(** E **)** …_, 
_sentencia_final → **while** **(** E **)** …_, 
_F → **(** E **)**_ (aportan **)**) 
_asignacion → id **=** E **;**_ (aporta **;**) <br>
 
FOLLOW(E') = FOLLOW(E) = {**)**, **;**} 
por: _E → T E'_ <br>
 
FOLLOW(T) = (FIRST(E') − {ε}) ∪ FOLLOW(E) ∪ FOLLOW(E') = {**+**, **-**, **)**, **;**}
por: _E → T E'_ 
_E' → **+** T E' | **-** T E'_ <br>
 
FOLLOW(T') = FOLLOW(T) = {**+**, **-**, **)**, **;**} 
por: _T → F T'_ <br>
 
FOLLOW(F) = (FIRST(T') − {ε}) ∪ FOLLOW(T) ∪ FOLLOW(T') = {__\*__, **/**, **+**, **-**, **)**, **;**} 
por: _T → F T'_ y _T' → __\*__ F T' | **/** F T'_ <br>
 
**Resumen:**
 
| No terminal | FOLLOW |
|---|---|
| programa | {\$} |
| declaraciones | {_**identificador**_, **if**, **while**} |
| declaraciones' | {_**identificador**_, **if**, **while**} |
| declaracion | {**int**, **float**, _**identificador**_, **if**, **while**} |
| tipo | {_**identificador**_} |
| lista_var | {**;**} |
| lista_var' | {**;**} |
| sentencias | {\$, **else**} |
| sentencias' | {\$, **else**} |
| asignacion | {_**identificador**_, **if**, **while**, \$, **else**} |
| sentencia_final | {\$, **else**} |
| E | {**)**, **;**} |
| E' | {**)**, **;**} |
| T | {**+**, **-**, **)**, **;**} |
| T' | {**+**, **-**, **)**, **;**} |
| F | {__\*__, **/**, **+**, **-**, **)**, **;**} |

4. Mostrar en el archivo la construcción de la tabla de análisis sintáctico predictivo para _G'_. (1 pt.)

Numeremos las producciones de _P'_ de la siguiente manera:

1. programa → declaraciones sentencias <br>
2. declaraciones → declaracion declaraciones' <br>
3. declaraciones' → declaracion declaraciones' <br>
4. declaraciones' → ε <br>
5. declaracion → tipo lista_var **;** <br>
6. tipo → **int** <br>
7. tipo → **float** <br>
8. lista_var → _**identificador**_ lista_var' <br>
9. lista_var' → **,** _**identificador**_ lista_var' <br>
10. lista_var' → ε <br> 
11. sentencias → asignacion sentencias' <br>
12. sentencias → sentencia_final <br>
13. sentencias' → sentencias <br>
14. sentencias' → ε <br>
15. asignacion → _**identificador**_ **=** E **;** <br>
16. sentencia_final → **if** **(** E **)** sentencias **else** sentencias <br>
17. sentencia_final → **while** **(** E **)** sentencias <br>
18. E → T E' <br>   
19. E' → **+** T E' <br>
20. E' → **-** T E' <br>
21. E' → ε <br>
22. T → F T' <br>
23. T' → __\*__ F T' <br>
24. T' → **/** F T' <br>
25. T' → ε <br>
26. F → _**identificador**_ <br>
27. F → _**numero**_ <br>
28. F → **(** E **)** <br>

construimos la tabla de análisis sintáctico predictivo para _G'_:

La tabla M tiene una fila por cada no terminal de _N'_ y una columna por cada terminal de _Σ_ más el fin de cadena \$. Se construye aplicando el siguiente algoritmo a cada producción **A → α** de _P'_:
 
1. Para cada terminal **a** en FIRST(α), se asigna `M[A, a] = A → α`.
2. Si **ε ∈ FIRST(α)**, para cada terminal **b** en FOLLOW(A) (incluido \$), se asigna `M[A, b] = A → α`.
3. Las celdas que no reciben ninguna producción quedan vacías y representan un error sintáctico.
Si ninguna celda recibe más de una producción, la gramática es LL(1).

Se usan los conjuntos FIRST y FOLLOW calculados en los puntos 2 y 3. En las producciones que no derivan ε solo se usa FIRST(α). En las que derivan ε (4, 10, 14, 21 y 25) se usa FOLLOW(A).

|N\Σ | **;** | **int** | **float** | **,** | _**identificador**_ | **=** | **if** | **(** | **)** | **else** | **while** | **+** | **-** | __\*__ | **/** | _**numero**_ | \$
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | ---
|programa       |   | 1 | 1 |   |   |   |   |   |   |   |   |   |   |   |   |   |  |
|declaraciones  |   | 2 | 2 |   |   |   |   |   |   |   |   |   |   |   |   |   |  |
|declaraciones' |   | 3 | 3 |   | 4 |   | 4 |   |   |   | 4 |   |   |   |   |   |  |
|declaracion    |   | 5 | 5 |   |   |   |   |   |   |   |   |   |   |   |   |   |  |
|tipo           |   | 6 | 7 |   |   |   |   |   |   |   |   |   |   |   |   |   |  |
|lista_var      |   |   |   |   | 8 |   |   |   |   |   |   |   |   |   |   |   |  |
|lista_var'     |10 |   |   | 9 |   |   |   |   |   |   |   |   |   |   |   |   |  |
|sentencias     |   |   |   |   |11 |   |12 |   |   |   |12 |   |   |   |   |   |  |
|sentencias'    |   |   |   |   |13 |   |13 |   |   |14 |13 |   |   |   |   |   | 14 |
|asignacion     |   |   |   |   |15 |   |   |   |   |   |   |   |   |   |   |   |  |
|sentencia_final|   |   |   |   |   |   |16 |   |   |   |17 |   |   |   |   |   |  |
|E              |   |   |   |   |18 |   |   |18 |   |   |   |   |   |   |   |18 |  |
|E'             |21 |   |   |   |   |   |   |   |21 |   |   |19 |20 |   |   |   |  |
|T              |   |   |   |   |22 |   |   |22 |   |   |   |   |   |   |   |22 |  |
|T'             |25 |   |   |   |   |   |   |   |25 |   |   |25 |25 |23 |24 |   |  |
|F              |   |   |   |   |26 |   |   |28 |   |   |   |   |   |   |   |27 |  |

Ninguna celda recibió más de una producción, por lo que no hay conflictos y _G'_ es LL(1). Las celdas vacías se interpretan como error sintáctico.

5. Sustituir el contenido del Analizador Léxico (lexer.ll) con el implementado en la segunda práctica. (0.5 pts.)

6. Definir en un comentario de _Symbols.hpp_ la gramática _G'_. (0.05 pts.)
7. Definir _Σ_ en un _**enum**_ de _Symbols.hpp_. (0.10 pts.)
8. Definir _N'_ en un _**enum**_ de _Symbols.hpp_. (0.10 pts.)

9. Cargar _N' ∪ Σ_ en _ParserLL.cpp_. (0.25 pts.) 
10. Cargar _P'_ en _ParserLL.cpp_. (0.25 pts.)
11. Cargar la tabla de análisis sintáctico predictivo en _ParserLL.cpp_. (0.25 pts.)

12. Implementar el algoritmo de análisis sintáctico de descenso predictivo en _ParserLL.cpp_ de modo que el programa acepte el archivo _prueba_. (4 pts.)
---
#### Extras

13. Documentar el código. (0.25pts)
14. Proponer 4 archivos de prueba nuevos, 2 válidos y 2 inválidos. (0.25pts)

Los archivos de prueba están en la carpeta `src/test/`:

| Archivo | Tipo | Qué prueba | Resultado esperado |
|---|---|---|---|
| `prueba_valida1` | válido | `if` con varias sentencias en el cuerpo y una expresión con precedencia de operadores | `Cadena aceptada` |
| `prueba_valida2` | válido | paréntesis, `-` y `/`, y un `while` con un `if` anidado de cuerpo múltiple | `Cadena aceptada` |
| `prueba_invalida1` | inválido | `int a a = 1;` (falta `,` o `;` en la declaración) | `ERROR DE SINTAXIS: token inesperado 'identificador'` |
| `prueba_invalida2` | inválido | `if` sin `else` | `ERROR DE SINTAXIS: se esperaba 'else' y se encontró 'fin de archivo'` |

Para probarlos, desde la carpeta `src/`:

```bash
$ make
$ ./compiler test/prueba_valida1
$ ./compiler test/prueba_valida2
$ ./compiler test/prueba_invalida1
$ ./compiler test/prueba_invalida2
```

O ejecutarlos todos a la vez con el Makefile:

```bash
$ make test          # los cuatro archivos
$ make test_valid    # solo los válidos
$ make test_invalid  # solo los inválidos
```