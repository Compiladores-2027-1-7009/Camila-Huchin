/**
 * ParserLL.cpp
 *
 * Analizador sintáctico de descenso predictivo (LL(1)) para el lenguaje C_1.
 * Usa la gramática G' (sin ambigüedad, sin recursividad izquierda y factorizada)
 * definida en Symbols.hpp, junto con el analizador léxico generado por Flex.
 *
 * Las producciones se numeran del 1 al 28 y la tabla de análisis predictivo
 * guarda, para cada par (no terminal, token), el número de la producción
 * que se debe aplicar (ver README, puntos 2 a 4).
 */
#include "headers/ParserLL.hpp"

/**
 * Nombre legible de un token, para los mensajes de error.
 * @param t el token
 * @return cadena con el lexema o la descripción del token
 */
static string nombre(Token t)
{
    switch(t){
      case t_int:    return "int";
      case t_float:  return "float";
      case t_id:     return "identificador";
      case t_numero: return "numero";
      case t_equal:  return "=";
      case t_pyc:    return ";";
      case t_coma:   return ",";
      case t_if:     return "if";
      case t_else:   return "else";
      case t_while:  return "while";
      case t_lpar:   return "(";
      case t_rpar:   return ")";
      case t_mas:    return "+";
      case t_menos:  return "-";
      case t_mul:    return "*";
      case t_div:    return "/";
      case t_eof:    return "fin de archivo";
      default:       return "desconocido";
    }
}


ParserLL::ParserLL(Lexer *lexer)
{
    this->lexer = lexer;
}

ParserLL::~ParserLL()
{
}

/*
 * Las llaves de grammar.syms deben ser únicas, pero Token y NoTerm empiezan
 * ambos en 0. Por eso:
 *   - terminales:    llave = valor del Token       (0 .. 16)
 *   - no-terminales: llave = NT_OFFSET + NoTerm    (17 .. 33)
 * NT_OFFSET es el número de terminales (t_eof .. t_numero).
 * Las producciones (Production) guardan estas mismas llaves en su
 * encabezado y cuerpo. La tabla de AS, en cambio, usa directamente los
 * valores de los enums NoTerm y Token.
 */
static const int NT_OFFSET = t_numero + 1;

/**
 * Llave en grammar.syms de un no terminal.
 * @param n el no terminal
 * @return NT_OFFSET + valor del no terminal
 */
static int nt(NoTerm n)
{
    return NT_OFFSET + (int)n;
}


/**
 * Carga en la gramática el conjunto de símbolos N' ∪ T.
 * Aprovecha que los valores de los enums Token y NoTerm son consecutivos.
 */
void ParserLL::loadSyms()
{
  /*********************************************
   * 4. Agregar todos los símbolos (N'∪T) de G'*
   *********************************************/

  // Número de terminales (incluye t_eof, que es $) y de no-terminales (incluye strEmpty, que es ε)
  grammar.setNum(t_numero + 1, F + 1);

  // Terminales: t_eof, t_int, ..., t_numero (valores consecutivos del enum Token)
  for (int i = t_eof; i <= t_numero; i++)
    grammar.addSymbol(i, Symbol((Token)i));

  // No terminales: strEmpty, programa, ..., F (valores consecutivos del enum NoTerm)
  for (int i = strEmpty; i <= F; i++)
    grammar.addSymbol(NT_OFFSET + i, Symbol((NoTerm)i));

  // Símbolo inicial S
  grammar.start = nt(programa);
   
}

/**
 * Carga en la gramática las 28 producciones de P'.
 * La clave de cada producción es su número en la tabla de AS.
 * Las producciones ε tienen como cuerpo {strEmpty}.
 */
void ParserLL::loadProds()
{
  /************************************************
   * 5. Agregar todas las producciones (P') de G' *
   ************************************************/  
    
  // programa → declaraciones sentencias
  grammar.addProd(1, Production(nt(programa), {nt(declaraciones), nt(sentencias)}));

  // declaraciones → declaracion declaraciones'
  grammar.addProd(2, Production(nt(declaraciones), {nt(declaracion), nt(declaracionesP)}));

  // declaraciones' → declaracion declaraciones' | ε
  grammar.addProd(3, Production(nt(declaracionesP), {nt(declaracion), nt(declaracionesP)}));
  grammar.addProd(4, Production(nt(declaracionesP), {nt(strEmpty)}));

  // declaracion → tipo lista_var ;
  grammar.addProd(5, Production(nt(declaracion), {nt(tipo), nt(lista_var), t_pyc}));

  // tipo → int | float
  grammar.addProd(6, Production(nt(tipo), {t_int}));
  grammar.addProd(7, Production(nt(tipo), {t_float}));

  // lista_var → id lista_var'
  grammar.addProd(8, Production(nt(lista_var), {t_id, nt(lista_varP)}));

  // lista_var' → , id lista_var' | ε
  grammar.addProd(9,  Production(nt(lista_varP), {t_coma, t_id, nt(lista_varP)}));
  grammar.addProd(10, Production(nt(lista_varP), {nt(strEmpty)}));

  // sentencias → asignacion sentencias' | sentencia_final
  grammar.addProd(11, Production(nt(sentencias), {nt(asignacion), nt(sentenciasP)}));
  grammar.addProd(12, Production(nt(sentencias), {nt(sentencia_final)}));

  // sentencias' → sentencias | ε
  grammar.addProd(13, Production(nt(sentenciasP), {nt(sentencias)}));
  grammar.addProd(14, Production(nt(sentenciasP), {nt(strEmpty)}));

  // asignacion → id = E ;
  grammar.addProd(15, Production(nt(asignacion), {t_id, t_equal, nt(E), t_pyc}));

  // sentencia_final → if ( E ) sentencias else sentencias | while ( E ) sentencias
  grammar.addProd(16, Production(nt(sentencia_final),
                      {t_if, t_lpar, nt(E), t_rpar, nt(sentencias), t_else, nt(sentencias)}));
  grammar.addProd(17, Production(nt(sentencia_final),
                      {t_while, t_lpar, nt(E), t_rpar, nt(sentencias)}));

  // E → T E'
  grammar.addProd(18, Production(nt(E), {nt(T), nt(EP)}));

  // E' → + T E' | - T E' | ε
  grammar.addProd(19, Production(nt(EP), {t_mas, nt(T), nt(EP)}));
  grammar.addProd(20, Production(nt(EP), {t_menos, nt(T), nt(EP)}));
  grammar.addProd(21, Production(nt(EP), {nt(strEmpty)}));

  // T → F T'
  grammar.addProd(22, Production(nt(T), {nt(F), nt(TP)}));

  // T' → * F T' | / F T' | ε
  grammar.addProd(23, Production(nt(TP), {t_mul, nt(F), nt(TP)}));
  grammar.addProd(24, Production(nt(TP), {t_div, nt(F), nt(TP)}));
  grammar.addProd(25, Production(nt(TP), {nt(strEmpty)}));

  // F → id | numero | ( E )
  grammar.addProd(26, Production(nt(F), {t_id}));
  grammar.addProd(27, Production(nt(F), {t_numero}));
  grammar.addProd(28, Production(nt(F), {t_lpar, nt(E), t_rpar}));
}

/**
 * Carga la tabla de análisis sintáctico predictivo.
 * table[A][a] = k significa: si el no terminal A está en la cima de la pila
 * y el token actual es a, se aplica la producción k.
 * Las celdas que no se asignan representan un error sintáctico.
 * Las filas con producciones ε (4, 10, 14, 21, 25) se llenan con FOLLOW(A).
 */
void ParserLL::loadTable()
{

  /*************************************************
   **     6.Cargar la tabla de AS predictivo      **
   *************************************************/

   table[programa][t_int] = 1;
   table[programa][t_float] = 1;

   table[declaraciones][t_int] = 2;
   table[declaraciones][t_float] = 2;

   table[declaracionesP][t_int] = 3;
   table[declaracionesP][t_float] = 3;
   table[declaracionesP][t_if] = 4;
   table[declaracionesP][t_while] = 4;
   table[declaracionesP][t_id] = 4;

   table[declaracion][t_int] = 5;   
   table[declaracion][t_float] = 5;

   table[tipo][t_int] = 6;
   table[tipo][t_float] = 7;

   table[lista_var][t_id] = 8;

   table[lista_varP][t_coma] = 9;
   table[lista_varP][t_pyc] = 10;

   table[sentencias][t_id]= 11;
   table[sentencias][t_if]= 12;
   table[sentencias][t_while]= 12;

   table[sentenciasP][t_id]= 13;
   table[sentenciasP][t_if]= 13;
   table[sentenciasP][t_while]= 13;
   table[sentenciasP][t_else]= 14;
   table[sentenciasP][t_eof]= 14;
   
   table[asignacion][t_id]= 15;

   table[sentencia_final][t_if]= 16;
   table[sentencia_final][t_while]= 17;

   table[E][t_id]= 18;
   table[E][t_numero]= 18;
   table[E][t_lpar]= 18;

   table[EP][t_mas]= 19;
   table[EP][t_menos]= 20;
   table[EP][t_rpar]= 21;
   table[EP][t_pyc]= 21;

   table[T][t_id]= 22;
   table[T][t_numero]= 22;
   table[T][t_lpar]= 22;

   table[TP][t_mul]= 23;
   table[TP][t_div]= 24;
   table[TP][t_mas]= 25;
   table[TP][t_menos]= 25;
   table[TP][t_rpar]= 25;
   table[TP][t_pyc]= 25;

   table[F][t_id]= 26;
   table[F][t_numero]= 27;
   table[F][t_lpar]= 28;
  
}

/**
 * Algoritmo de análisis sintáctico de descenso predictivo (no recursivo).
 * Se sigue el Algoritmo 14 (análisis sintáctico LL) del cuaderno de compiladores, página 80.
 *
 * La pila contiene los símbolos que faltan por reconocer; en la cima está el
 * siguiente símbolo esperado y en el fondo el símbolo de fin de entrada ($ = t_eof).
 * El token actual (atributo token) hace el papel del apuntador a la cadena de entrada:
 * se avanza con token = eat().
 *
 * Sea X el símbolo en la cima de la pila y a el token actual:
 *   - X terminal y X == a:  se saca X de la pila y se consume la entrada.
 *   - X terminal y X != a:  error sintáctico.
 *   - X no terminal:        se busca table[X][a].
 *       - Si hay producción k: se saca X y se apila su cuerpo de derecha a izquierda,
 *         de modo que el primer símbolo del cuerpo quede en la cima. Las producciones ε
 *         (cuerpo strEmpty) no apilan nada.
 *       - Si no hay celda: error sintáctico.
 * La cadena se acepta si al llegar al $ de la pila el token actual también es $.
 *
 * @return 0 si la cadena es aceptada. Si hay un error, error() termina el programa.
 */
int ParserLL::parse()
{
  /**************************************************
   ** 7. Implementar el algoritmo de AS predictivo **
   **************************************************/

  // main.cpp no llama a las funciones de carga, por lo que se hace aquí,
  // antes de usar la gramática y la tabla
  loadSyms();
  loadProds();
  loadTable();

  //Auxiliares
  stack<Symbol> pila;    
  map<Token, int>::iterator accion;    
  vector<int> body;    
  Symbol X;

  token = eat(); //primer caracter de entrada
  pila.push(grammar.getSym(t_eof)); //símbolo de fin de entrada
  pila.push(grammar.getSym(grammar.start)); //símbolo inicial S
  X = pila.top(); //símbolo en el tope de la pila

  // Se repite mientras la cima no sea el $. Se pregunta primero por el tipo porque
  // Value es una union: getToken() de un no terminal devolvería su número como si fuera un token
  while (X.getType() == SymType::nonterminal || X.getToken() != t_eof){
    if(X.getType() == SymType::terminal && X.getToken() == token){
        // Terminal que coincide con la entrada: se consume
        pila.pop();
        token = eat();
    }else if(X.getType() == SymType::terminal && X.getToken() != token){
        // Terminal en la cima que no coincide con la entrada
        error("ERROR DE SINTAXIS: se esperaba '" + nombre(X.getToken()) + "' y se encontró '" + nombre(token) + "' en la línea " + to_string(lexer->getLine()));
    }else if(X.getType() == SymType::nonterminal){
        // No terminal: se consulta la tabla (find y no [], para no crear celdas vacías con valor 0)
        accion = table[X.getNoTerm()].find(token);
        if(accion != table[X.getNoTerm()].end()){
            // Se sustituye X por el cuerpo de la producción, apilado en orden inverso
            pila.pop();                
            body = grammar.getProd(accion->second).getBody();
            for(int i = body.size() - 1; i >= 0; i--){
                if(body[i] == nt(strEmpty)) continue; //no empujar ε
                pila.push(grammar.getSym(body[i]));
            }
        }else{
            // No hay celda en la tabla (X es no terminal)
            error("ERROR DE SINTAXIS: token inesperado '" + nombre(token) + "' en la línea " + to_string(lexer->getLine()));
        }
    }
    X = pila.top(); //se actualiza la cima para la siguiente iteración
  }

  // La pila solo tiene el $. Se acepta si también se terminó la entrada
  if(X.getToken() == t_eof && token == t_eof){
    aceptar("Cadena aceptada");
  }else{
    // Terminó la pila pero sobra entrada
    error("ERROR DE SINTAXIS: se esperaba fin de archivo y se encontró '" + nombre(token) + "' en la línea " + to_string(lexer->getLine()));       
  }
  return 0;
}

/**
 * Imprime un mensaje de error sintáctico y termina el programa.
 * @param msg mensaje a imprimir
 */
void ParserLL::error(string msg)
{
    cout<<msg<<endl;
    exit(EXIT_FAILURE);
}

/**
 * Consume la entrada: pide el siguiente token al analizador léxico.
 * No actualiza el atributo token; quien llama debe asignarlo (token = eat()).
 * @return el siguiente token de la entrada (t_eof al terminar el archivo)
 */
Token ParserLL::eat()
{
    return (Token) lexer->yylex();    
}

/**
 * Imprime el mensaje de aceptación de la cadena.
 * @param msg mensaje a imprimir
 */
void ParserLL::aceptar(string msg)
{
    cout<<msg<<endl;
}