==== chunk 1
static int __ravifunc_1(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
TValue ival0; settt_(&ival0, LUA_TNUMINT);
TValue fval0; settt_(&fval0, LUA_TNUMFLT);
TValue bval0; settt_(&bval0, LUA_TBOOLEAN);
TValue ival1; settt_(&ival1, LUA_TNUMINT);
TValue fval1; settt_(&fval1, LUA_TNUMFLT);
TValue bval1; settt_(&bval1, LUA_TBOOLEAN);
TValue ival2; settt_(&ival2, LUA_TNUMINT);
TValue fval2; settt_(&fval2, LUA_TNUMFLT);
TValue bval2; settt_(&bval2, LUA_TBOOLEAN);
TValue nilval; setnilvalue(&nilval);
L0:
// CLOSURE {Proc%2} {T(0)}
raviV_op_closure(L, ci, cl, 0, 0);
base = ci->u.l.base;
// STOREGLOBAL {T(0)} {Upval(_ENV), 'from_dmy1' Ks(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *src = R(0);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// CLOSURE {Proc%3} {T(0)}
raviV_op_closure(L, ci, cl, 0, 1);
base = ci->u.l.base;
// STOREGLOBAL {T(0)} {Upval(_ENV), 'from_dmy2' Ks(1)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(1);
 TValue *src = R(0);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// RET {L1}
{
luaF_close(L, base, LUA_OK);
base = ci->u.l.base;
}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 0;
 if (wanted == -1) wanted = available;
 int j = 0;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
L1:
 return result;
Lbounds_error:
 raviX__error_code = 13;
Lraise_error:
 raviV_raise_error(L, raviX__error_code); /* does not return */
 return result;
}
static int __ravifunc_2(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0, raviX__i_3 = 0, raviX__i_4 = 0, raviX__i_5 = 0, raviX__i_6 = 0, raviX__i_7 = 0, raviX__i_8 = 0, raviX__i_9 = 0, raviX__i_10 = 0;
TValue ival0; settt_(&ival0, LUA_TNUMINT);
TValue fval0; settt_(&fval0, LUA_TNUMFLT);
TValue bval0; settt_(&bval0, LUA_TBOOLEAN);
TValue ival1; settt_(&ival1, LUA_TNUMINT);
TValue fval1; settt_(&fval1, LUA_TNUMFLT);
TValue bval1; settt_(&bval1, LUA_TBOOLEAN);
TValue ival2; settt_(&ival2, LUA_TNUMINT);
TValue fval2; settt_(&fval2, LUA_TNUMFLT);
TValue bval2; settt_(&bval2, LUA_TBOOLEAN);
TValue nilval; setnilvalue(&nilval);
L0:
// TOINT {local(y, 0)}
{
 TValue *ra = R(0);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// TOINT {local(m, 1)}
{
 TValue *ra = R(1);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// TOINT {local(d, 2)}
{
 TValue *ra = R(2);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// BR {L2}
goto L2;
L1:
 return result;
Lbounds_error:
 raviX__error_code = 13;
Lraise_error:
 raviV_raise_error(L, raviX__error_code); /* does not return */
 return result;
L2:
// LEii {local(m, 1), 2 Kint(0)} {Tbool(5)}
{ raviX__i_5 = ivalue(R(1)) <= 2LL; }
// CBR {Tbool(5)} {L3, L4}
{ if (raviX__i_5 != 0) goto L3; else goto L4; }
L3:
// SUBii {local(y, 0), 1 Kint(1)} {Tint(5)}
{ raviX__i_5 = intop(-, ivalue(R(0)), 1LL); }
// MOVi {Tint(5)} {local(y, 0)}
{
 TValue *dst_reg = R(0);
 setivalue(dst_reg, raviX__i_5);
}
// BR {L4}
goto L4;
L4:
// INIT {Tint(0)}
raviX__i_0 = 0LL;
// BR {L5}
goto L5;
L5:
// LEii {0 Kint(2), local(y, 0)} {Tbool(5)}
{ raviX__i_5 = 0LL <= ivalue(R(0)); }
// CBR {Tbool(5)} {L6, L7}
{ if (raviX__i_5 != 0) goto L6; else goto L7; }
L6:
// IDIV {local(y, 0), 400 Kint(3)} {Tint(5)}
{
 TValue *ra = &ival0; ival0.value_.i = raviX__i_5;
 TValue *rb = R(0);
 TValue *rc = &ival2; ival2.value_.i = 400LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
 raviX__i_5 =  ivalue(ra);
}
// MOVi {Tint(5)} {Tint(0)}
raviX__i_0 = raviX__i_5;
// BR {L8}
goto L8;
L7:
// SUBii {local(y, 0), 399 Kint(4)} {Tint(6)}
{ raviX__i_6 = intop(-, ivalue(R(0)), 399LL); }
// IDIV {Tint(6), 400 Kint(3)} {Tint(5)}
{
 TValue *ra = &ival0; ival0.value_.i = raviX__i_5;
 TValue *rb = &ival1; ival1.value_.i = raviX__i_6;
 TValue *rc = &ival2; ival2.value_.i = 400LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
 raviX__i_5 =  ivalue(ra);
}
// MOVi {Tint(5)} {Tint(0)}
raviX__i_0 = raviX__i_5;
// BR {L8}
goto L8;
L8:
// MULii {Tint(0), 400 Kint(3)} {Tint(6)}
{ raviX__i_6 = intop(*, raviX__i_0, 400LL); }
// SUBii {local(y, 0), Tint(6)} {Tint(5)}
{ raviX__i_5 = intop(-, ivalue(R(0)), raviX__i_6); }
// MOVi {Tint(5)} {Tint(1)}
raviX__i_1 = raviX__i_5;
// INIT {Tint(2)}
raviX__i_2 = 0LL;
// BR {L9}
goto L9;
L9:
// LTii {2 Kint(0), local(m, 1)} {Tbool(5)}
{ raviX__i_5 = 2LL < ivalue(R(1)); }
// CBR {Tbool(5)} {L10, L11}
{ if (raviX__i_5 != 0) goto L10; else goto L11; }
L10:
// MOVi {-3 Kint(5)} {Tint(2)}
raviX__i_2 = -3LL;
// BR {L12}
goto L12;
L11:
// MOVi {9 Kint(6)} {Tint(2)}
raviX__i_2 = 9LL;
// BR {L12}
goto L12;
L12:
// ADDii {local(m, 1), Tint(2)} {Tint(10)}
{ raviX__i_10 = intop(+, ivalue(R(1)), raviX__i_2); }
// MULii {153 Kint(7), Tint(10)} {Tint(9)}
{ raviX__i_9 = intop(*, 153LL, raviX__i_10); }
// ADDii {Tint(9), 2 Kint(0)} {Tint(8)}
{ raviX__i_8 = intop(+, raviX__i_9, 2LL); }
// IDIV {Tint(8), 5 Kint(8)} {Tint(7)}
{
 TValue *ra = &ival0; ival0.value_.i = raviX__i_7;
 TValue *rb = &ival1; ival1.value_.i = raviX__i_8;
 TValue *rc = &ival2; ival2.value_.i = 5LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
 raviX__i_7 =  ivalue(ra);
}
// ADDii {Tint(7), local(d, 2)} {Tint(6)}
{ raviX__i_6 = intop(+, raviX__i_7, ivalue(R(2))); }
// SUBii {Tint(6), 1 Kint(1)} {Tint(5)}
{ raviX__i_5 = intop(-, raviX__i_6, 1LL); }
// MOVi {Tint(5)} {Tint(3)}
raviX__i_3 = raviX__i_5;
// MULii {Tint(1), 365 Kint(9)} {Tint(8)}
{ raviX__i_8 = intop(*, raviX__i_1, 365LL); }
// IDIV {Tint(1), 4 Kint(10)} {Tint(9)}
{
 TValue *ra = &ival0; ival0.value_.i = raviX__i_9;
 TValue *rb = &ival1; ival1.value_.i = raviX__i_1;
 TValue *rc = &ival2; ival2.value_.i = 4LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
 raviX__i_9 =  ivalue(ra);
}
// ADDii {Tint(8), Tint(9)} {Tint(7)}
{ raviX__i_7 = intop(+, raviX__i_8, raviX__i_9); }
// IDIV {Tint(1), 100 Kint(11)} {Tint(8)}
{
 TValue *ra = &ival0; ival0.value_.i = raviX__i_8;
 TValue *rb = &ival1; ival1.value_.i = raviX__i_1;
 TValue *rc = &ival2; ival2.value_.i = 100LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
 raviX__i_8 =  ivalue(ra);
}
// SUBii {Tint(7), Tint(8)} {Tint(6)}
{ raviX__i_6 = intop(-, raviX__i_7, raviX__i_8); }
// ADDii {Tint(6), Tint(3)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_6, raviX__i_3); }
// MOVi {Tint(5)} {Tint(4)}
raviX__i_4 = raviX__i_5;
// MULii {Tint(0), 146097 Kint(12)} {Tint(7)}
{ raviX__i_7 = intop(*, raviX__i_0, 146097LL); }
// ADDii {Tint(7), Tint(4)} {Tint(6)}
{ raviX__i_6 = intop(+, raviX__i_7, raviX__i_4); }
// SUBii {Tint(6), 719468 Kint(13)} {Tint(5)}
{ raviX__i_5 = intop(-, raviX__i_6, 719468LL); }
// RET {Tint(5)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 TValue *dst_reg = S(0);
 setivalue(dst_reg, raviX__i_5);
}
 }
 j++;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
}
static int __ravifunc_3(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
TValue ival0; settt_(&ival0, LUA_TNUMINT);
TValue fval0; settt_(&fval0, LUA_TNUMFLT);
TValue bval0; settt_(&bval0, LUA_TBOOLEAN);
TValue ival1; settt_(&ival1, LUA_TNUMINT);
TValue fval1; settt_(&fval1, LUA_TNUMFLT);
TValue bval1; settt_(&bval1, LUA_TBOOLEAN);
TValue ival2; settt_(&ival2, LUA_TNUMINT);
TValue fval2; settt_(&fval2, LUA_TNUMFLT);
TValue bval2; settt_(&bval2, LUA_TBOOLEAN);
TValue nilval; setnilvalue(&nilval);
L0:
// BR {L2}
goto L2;
L1:
 return result;
Lbounds_error:
 raviX__error_code = 13;
Lraise_error:
 raviV_raise_error(L, raviX__error_code); /* does not return */
 return result;
L2:
// LE {local(m, 1), 2 Kint(0)} {T(0)}
{
 int result = 0;
 TValue *rb = R(1);
 TValue *rc = &ival1; ival1.value_.i = 2LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) <= ivalue(rc));
 else {
  result = luaV_lessequal(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(8), result != 0);
}
// CBR {T(0)} {L3, L4}
{
const TValue *src_reg = R(8);
if (!l_isfalse(src_reg)) goto L3;
else goto L4;
}
L3:
// SUB {local(y, 0), 1 Kint(1)} {T(0)}
{
 TValue *ra = R(8);
 TValue *rb = R(0);
 TValue *rc = &ival0; ival0.value_.i = 1LL;
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i - ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n - nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_SUB);
  base = ci->u.l.base;
 }
}
// MOV {T(0)} {local(y, 0)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L4}
goto L4;
L4:
// INIT {local(era, 3)}
{
 TValue *dst_reg = R(3);
 setnilvalue(dst_reg);
}
// BR {L5}
goto L5;
L5:
// LE {0 Kint(2), local(y, 0)} {T(0)}
{
 int result = 0;
 TValue *rb = &ival0; ival0.value_.i = 0LL;
 TValue *rc = R(0);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) <= ivalue(rc));
 else {
  result = luaV_lessequal(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(8), result != 0);
}
// CBR {T(0)} {L6, L7}
{
const TValue *src_reg = R(8);
if (!l_isfalse(src_reg)) goto L6;
else goto L7;
}
L6:
// IDIV {local(y, 0), 400 Kint(3)} {T(0)}
{
 TValue *ra = R(8);
 TValue *rb = R(0);
 TValue *rc = &ival2; ival2.value_.i = 400LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
}
// MOV {T(0)} {local(era, 3)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L8}
goto L8;
L7:
// SUB {local(y, 0), 399 Kint(4)} {T(1)}
{
 TValue *ra = R(9);
 TValue *rb = R(0);
 TValue *rc = &ival0; ival0.value_.i = 399LL;
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i - ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n - nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_SUB);
  base = ci->u.l.base;
 }
}
// IDIV {T(1), 400 Kint(3)} {T(0)}
{
 TValue *ra = R(8);
 TValue *rb = R(9);
 TValue *rc = &ival2; ival2.value_.i = 400LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
}
// MOV {T(0)} {local(era, 3)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L8}
goto L8;
L8:
// MUL {local(era, 3), 400 Kint(3)} {T(1)}
{
 TValue *ra = R(9);
 TValue *rb = R(3);
 TValue *rc = &ival0; ival0.value_.i = 400LL;
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i * ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n * nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_MUL);
  base = ci->u.l.base;
 }
}
// SUB {local(y, 0), T(1)} {T(0)}
{
 TValue *ra = R(8);
 TValue *rb = R(0);
 TValue *rc = R(9);
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i - ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n - nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_SUB);
  base = ci->u.l.base;
 }
}
// MOV {T(0)} {local(yoe, 4)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(4);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// INIT {local(tmp, 5)}
{
 TValue *dst_reg = R(5);
 setnilvalue(dst_reg);
}
// BR {L9}
goto L9;
L9:
// LT {2 Kint(0), local(m, 1)} {T(0)}
{
 int result = 0;
 TValue *rb = &ival0; ival0.value_.i = 2LL;
 TValue *rc = R(1);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) < ivalue(rc));
 else {
  result = luaV_lessthan(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(8), result != 0);
}
// CBR {T(0)} {L10, L11}
{
const TValue *src_reg = R(8);
if (!l_isfalse(src_reg)) goto L10;
else goto L11;
}
L10:
// MOV {-3 Kint(5)} {local(tmp, 5)}
{
 TValue *dst_reg = R(5);
 setivalue(dst_reg, -3LL);
}
// BR {L12}
goto L12;
L11:
// MOV {9 Kint(6)} {local(tmp, 5)}
{
 TValue *dst_reg = R(5);
 setivalue(dst_reg, 9LL);
}
// BR {L12}
goto L12;
L12:
// ADD {local(m, 1), local(tmp, 5)} {T(5)}
{
 TValue *ra = R(13);
 TValue *rb = R(1);
 TValue *rc = R(5);
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i + ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n + nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_ADD);
  base = ci->u.l.base;
 }
}
// MUL {153 Kint(7), T(5)} {T(4)}
{
 TValue *ra = R(12);
 TValue *rb = &ival0; ival0.value_.i = 153LL;
 TValue *rc = R(13);
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i * ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n * nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_MUL);
  base = ci->u.l.base;
 }
}
// ADD {T(4), 2 Kint(0)} {T(3)}
{
 TValue *ra = R(11);
 TValue *rb = R(12);
 TValue *rc = &ival0; ival0.value_.i = 2LL;
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i + ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n + nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_ADD);
  base = ci->u.l.base;
 }
}
// IDIV {T(3), 5 Kint(8)} {T(2)}
{
 TValue *ra = R(10);
 TValue *rb = R(11);
 TValue *rc = &ival2; ival2.value_.i = 5LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
}
// ADD {T(2), local(d, 2)} {T(1)}
{
 TValue *ra = R(9);
 TValue *rb = R(10);
 TValue *rc = R(2);
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i + ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n + nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_ADD);
  base = ci->u.l.base;
 }
}
// SUB {T(1), 1 Kint(1)} {T(0)}
{
 TValue *ra = R(8);
 TValue *rb = R(9);
 TValue *rc = &ival0; ival0.value_.i = 1LL;
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i - ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n - nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_SUB);
  base = ci->u.l.base;
 }
}
// MOV {T(0)} {local(doy, 6)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MUL {local(yoe, 4), 365 Kint(9)} {T(3)}
{
 TValue *ra = R(11);
 TValue *rb = R(4);
 TValue *rc = &ival0; ival0.value_.i = 365LL;
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i * ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n * nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_MUL);
  base = ci->u.l.base;
 }
}
// IDIV {local(yoe, 4), 4 Kint(10)} {T(4)}
{
 TValue *ra = R(12);
 TValue *rb = R(4);
 TValue *rc = &ival2; ival2.value_.i = 4LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
}
// ADD {T(3), T(4)} {T(2)}
{
 TValue *ra = R(10);
 TValue *rb = R(11);
 TValue *rc = R(12);
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i + ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n + nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_ADD);
  base = ci->u.l.base;
 }
}
// IDIV {local(yoe, 4), 100 Kint(11)} {T(3)}
{
 TValue *ra = R(11);
 TValue *rb = R(4);
 TValue *rc = &ival2; ival2.value_.i = 100LL;
 luaO_arith(L, 6, rb, rc, ra);
base = ci->u.l.base;
}
// SUB {T(2), T(3)} {T(1)}
{
 TValue *ra = R(9);
 TValue *rb = R(10);
 TValue *rc = R(11);
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i - ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n - nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_SUB);
  base = ci->u.l.base;
 }
}
// ADD {T(1), local(doy, 6)} {T(0)}
{
 TValue *ra = R(8);
 TValue *rb = R(9);
 TValue *rc = R(6);
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i + ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n + nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_ADD);
  base = ci->u.l.base;
 }
}
// MOV {T(0)} {local(doe, 7)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MUL {local(era, 3), 146097 Kint(12)} {T(2)}
{
 TValue *ra = R(10);
 TValue *rb = R(3);
 TValue *rc = &ival0; ival0.value_.i = 146097LL;
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i * ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n * nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_MUL);
  base = ci->u.l.base;
 }
}
// ADD {T(2), local(doe, 7)} {T(1)}
{
 TValue *ra = R(9);
 TValue *rb = R(10);
 TValue *rc = R(7);
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i + ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n + nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_ADD);
  base = ci->u.l.base;
 }
}
// SUB {T(1), 719468 Kint(13)} {T(0)}
{
 TValue *ra = R(8);
 TValue *rb = R(9);
 TValue *rc = &ival0; ival0.value_.i = 719468LL;
 lua_Integer i = 0;
 lua_Integer ic = 0;
 lua_Number n = 0.0;
 lua_Number nc = 0.0;
 if (ttisinteger(rb) && ttisinteger(rc)) {
  i = ivalue(rb);
  ic = ivalue(rc);
  setivalue(ra, (i - ic));
 } else if (tonumberns(rb, n) && tonumberns(rc, nc)) {
  setfltvalue(ra, (n - nc));
 } else {
  luaT_trybinTM(L, rb, rc, ra, TM_SUB);
  base = ci->u.l.base;
 }
}
// RET {T(0)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = S(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
 }
 j++;
 while (j < wanted) {
  setnilvalue(S(j));
  j++;
 }
 L->top = S(0) + wanted;
 L->ci = ci->previous;
}
goto L1;
}
EXPORT LClosure *mymain(lua_State *L) {
 LClosure *cl = luaF_newLclosure(L, 1);
 setclLvalue(L, L->top, cl);
 luaD_inctop(L);
 cl->p = luaF_newproto(L);
 Proto *f = cl->p;
 f->ravi_jit.jit_function = __ravifunc_1;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 0;
 f->is_vararg = 0;
 f->maxstacksize = 1;
 f->k = luaM_newvector(L, 2, TValue);
 f->sizek = 2;
 for (int i = 0; i < 2; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "from_dmy2", 9));
 }
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "from_dmy1", 9));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 1;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 f->p = luaM_newvector(L, 2, Proto *);
 f->sizep = 2;
 for (int i = 0; i < 2; i++)
   f->p[i] = NULL;
 f->p[0] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[0];
 f->ravi_jit.jit_function = __ravifunc_2;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 3;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[1] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[1];
 f->ravi_jit.jit_function = __ravifunc_3;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 3;
 f->is_vararg = 0;
 f->maxstacksize = 14;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 return cl;
}
==== 1 chunks compiled
