# README borrador (temporal)

Este archivo guarda el contenido que luego puede pasar a `README.md`.
Se mantiene aparte mientras terminamos el codigo.

## Objetivo del proyecto
- Resolver sistemas de ecuaciones `Ax = b` con factorizacion LU.
- Mostrar tambien la descomposicion LU basada en el pseudocodigo del proyecto.

## Programas actuales
- `src/main.cpp`: resuelve `Ax = b` con LU y redondeo parcial.
- `src/descompocicon.cpp`: hace descomposicion LU sin redondeo (segun pseudocodigo) e imprime `L` y `U`.
- `src/substitute.cpp`: aplica el pseudocodigo `Substitute(a,n,b,x)` usando una matriz LU compacta e imprime `x`.
- `src/ludecomp.cpp`: implementa `Ludecomp(a,b,n,tol,x,er)` completo (Decompose + Pivot + Substitute) con redondeo parcial escalado.
- `src/prototipo-1.cpp`: prototipo guiado con ejemplos de ecuaciones y explicacion paso a paso de todo el proceso.

## Comandos
- Compilar todo: `make`
- Ejecutar solver: `make run`
- Ejecutar descomposicion: `make run_descompocicon`
- Ejecutar substitute: `make run_substitute`
- Ejecutar ludecomp completo: `make run_ludecomp`
- Ejecutar prototipo guiado: `make run_prototipo1`
- Limpiar binarios: `make clean`

## Pseudocodigo base de descomposicion
```text
SUB Decompose (a, n)
 DOFOR k = 1, n - 1
  DOFOR i = k + 1, n
   factor = a(i,k)/a(k,k)
   a(i,k) = factor
   DOFOR j = k + 1, n
    a(i,j) = a(i,j) - factor * a(k,j)
   END DO
  END DO
 END DO
END Decompose
```

## Ejemplo: resolver `Ax = b` (`make run`)
```text
Entrada:
n = 3
A =
2 1 1
4 -6 0
-2 7 2
b =
5 -2 9

Salida esperada aproximada:
Solucion aproximada (vector x):
x1 = 1.000000
x2 = 1.000000
x3 = 2.000000
```

## Ejemplo: descomposicion LU (`make run_descompocicon`)
```text
Entrada:
n = 3
A =
2 1 1
4 -6 0
-2 7 2

Salida esperada aproximada:
Matriz L:
    1.000000     0.000000     0.000000
    2.000000     1.000000     0.000000
   -1.000000    -1.000000     1.000000

Matriz U:
    2.000000     1.000000     1.000000
    0.000000    -8.000000    -2.000000
    0.000000     0.000000     1.000000
```

## Nota importante
- `src/descompocicon.cpp` sigue el pseudocodigo sin redondeo; si aparece un redondeo cero, el programa detiene la descomposicion.

## Pseudocodigo base de sustitucion
```text
SUB Substitute (a, n, b, x)
 'sustitucion hacia adelante
 DOFOR i = 2, n
  sum = b(i)
  DOFOR j = 1, i - 1
   sum = sum - a(i,j) * b(j)
  END DO
  b(i) = sum
 END DO

 'sustitucion hacia atras
 x(n) = b(n) / a(n,n)
 DOFOR i = n - 1, 1, -1
  sum = 0
  DOFOR j = i + 1, n
   sum = sum + a(i,j) * x(j)
  END DO
  x(i) = (b(i) - sum) / a(i,i)
 END DO
END Substitute
```

## Ejemplo: substitute (`make run_substitute`)
```text
Entrada:
n = 3
a (LU compacta) =
2 1 1
2 -8 -2
-1 -1 1
b =
5 -2 9

Salida esperada aproximada:
Vector solucion x:
x1 = 1.000000
x2 = 1.000000
x3 = 2.000000
```

## Ejemplo: ludecomp completo (`make run_ludecomp`)
```text
Entrada:
n = 3
A =
2 1 1
4 -6 0
-2 7 2
b =
5 -2 9
tol =
1e-12

Salida esperada aproximada:
er = 0
Vector solucion x:
x1 = 1.000000
x2 = 1.000000
x3 = 2.000000
```
