    a = 3
    b = 0
    _t2 = a > 2
    si_falso _t2 ir _L1
    _t3 = b == 0
    si_falso _t3 ir _L1
    _t1 = verdadero
    ir _L2
_L1:
    _t1 = falso
_L2:
    p = _t1
    _t5 = a < 2
    si _t5 ir _L5
    _t6 = b != 0
    si_falso _t6 ir _L3
_L5:
    _t4 = verdadero
    ir _L4
_L3:
    _t4 = falso
_L4:
    q = _t4
    escribir p
    escribir q
    _t7 = ! p
    escribir _t7
    si_falso p ir _L6
    si_falso q ir _L6
    _t8 = verdadero
    ir _L7
_L6:
    _t8 = falso
_L7:
    _t9 = ! _t8
    escribir _t9
    si p ir _L10
    si_falso q ir _L8
_L10:
    _t10 = verdadero
    ir _L9
_L8:
    _t10 = falso
_L9:
    escribir _t10
    fin_linea
    _t11 = b != 0
    si_falso _t11 ir _L11
    _t12 = a / b
    _t13 = _t12 > 1
    si_falso _t13 ir _L11
    escribir "no debe imprimirse"
    fin_linea
    ir _L12
_L11:
    escribir "cortocircuito con &&"
    fin_linea
_L12:
    _t14 = b == 0
    si _t14 ir _L14
    _t15 = a / b
    _t16 = _t15 > 1
    si_falso _t16 ir _L13
_L14:
    escribir "cortocircuito con ||"
    fin_linea
_L13:
