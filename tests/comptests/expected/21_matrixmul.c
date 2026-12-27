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
// NEWTABLE {T(0)}
{
 TValue *ra = R(1);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// MOV {T(0)} {local(matrix, 0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CLOSURE {Proc%2} {T(0)}
raviV_op_closure(L, ci, cl, 1, 0);
base = ci->u.l.base;
// PUTsk {T(0)} {local(matrix, 0), 'T' Ks(0)}
{
 TValue *tab = R(0);
 TValue *key = K(0);
 TValue *src = R(1);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// CLOSURE {Proc%3} {T(0)}
raviV_op_closure(L, ci, cl, 1, 1);
base = ci->u.l.base;
// PUTsk {T(0)} {local(matrix, 0), 'mul' Ks(1)}
{
 TValue *tab = R(0);
 TValue *key = K(1);
 TValue *src = R(1);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// CLOSURE {Proc%4} {T(0)}
raviV_op_closure(L, ci, cl, 1, 2);
base = ci->u.l.base;
// PUTsk {T(0)} {local(matrix, 0), 'gen' Ks(2)}
{
 TValue *tab = R(0);
 TValue *key = K(2);
 TValue *src = R(1);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// MOV {local(matrix, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// RET {T(0)} {L1}
{
luaF_close(L, base, LUA_OK);
base = ci->u.l.base;
}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 1;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 const TValue *src_reg = R(1);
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
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0, raviX__i_3 = 0, raviX__i_4 = 0, raviX__i_5 = 0, raviX__i_6 = 0, raviX__i_7 = 0, raviX__i_8 = 0, raviX__i_9 = 0, raviX__i_10 = 0, raviX__i_11 = 0;
lua_Number raviX__f_0 = 0;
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
// TOTABLE {local(a, 0)}
{
 TValue *ra = R(0);
 if (!ttisLtable(ra)) {
  raviX__error_code = 4;
  goto Lraise_error;
 }
}
// LEN {local(a, 0)} {T(0)}
{
 TValue *len = R(3);
 TValue *obj = R(0);
 luaV_objlen(L, len, obj);
base = ci->u.l.base;
}
// TGETik {local(a, 0), 1 Kint(0)} {T(2)}
{
 TValue *tab = R(0);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *dst = R(5);
 raviV_gettable_i(L, tab, key, dst);
 base = ci->u.l.base;
}
// LEN {T(2)} {T(1)}
{
 TValue *len = R(4);
 TValue *obj = R(5);
 luaV_objlen(L, len, obj);
base = ci->u.l.base;
}
// NEWTABLE {T(2)}
{
 TValue *ra = R(5);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// TOINT {T(0)}
{
 TValue *ra = R(3);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOVi {T(0)} {Tint(0)}
{
TValue *reg = R(3);
raviX__i_0 = ivalue(reg);
}
// TOINT {T(1)}
{
 TValue *ra = R(4);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOVi {T(1)} {Tint(1)}
{
TValue *reg = R(4);
raviX__i_1 = ivalue(reg);
}
// MOV {T(2)} {local(x, 1)}
{
 const TValue *src_reg = R(5);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {1 Kint(0)} {Tint(3)}
raviX__i_3 = 1LL;
// MOV {Tint(1)} {Tint(4)}
raviX__i_4 = raviX__i_1;
// MOV {1 Kint(0)} {Tint(5)}
raviX__i_5 = 1LL;
// SUBii {Tint(3), Tint(5)} {Tint(3)}
{ raviX__i_3 = intop(-, raviX__i_3, raviX__i_5); }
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
// ADDii {Tint(3), Tint(5)} {Tint(3)}
{ raviX__i_3 = intop(+, raviX__i_3, raviX__i_5); }
// BR {L3}
goto L3;
L3:
// LTii {Tint(4), Tint(3)} {Tbool(6)}
{ raviX__i_6 = raviX__i_4 < raviX__i_3; }
// CBR {Tbool(6)} {L5, L4}
{ if (raviX__i_6 != 0) goto L5; else goto L4; }
L4:
// MOV {Tint(3)} {Tint(2)}
raviX__i_2 = raviX__i_3;
// LOADGLOBAL {Upval(_ENV), 'table' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(3);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {T(0), 'numarray' Ks(1)} {T(0)}
{
 TValue *tab = R(3);
 TValue *key = K(1);
 TValue *dst = R(3);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// CALL {T(0), Tint(1), 0E0 Kflt(0)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(5);
 setfltvalue(dst_reg, 0E0 );
}
{
 TValue *dst_reg = R(4);
 setivalue(dst_reg, raviX__i_1);
}
 L->top = R(3) + 3;
{
 TValue *ra = R(3);
 int result = luaD_precall(L, ra, 1, 1);
 if (result) {
  if (result == 1 && 1 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// TOFARRAY {T(0[0..])}
{
 TValue *ra = R(3);
 if (!ttisfarray(ra)) {
  raviX__error_code = 3;
  goto Lraise_error;
 }
}
// MOV {T(0[0..])} {local(xi, 2)}
{
 const TValue *src_reg = R(3);
 TValue *dst_reg = R(2);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(xi, 2)} {T(0)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// TPUTik {T(0)} {local(x, 1), Tint(2)}
{
 TValue *tab = R(1);
 TValue *key = &ival0; ival0.value_.i = raviX__i_2;
 TValue *src = R(3);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// MOV {1 Kint(0)} {Tint(8)}
raviX__i_8 = 1LL;
// MOV {Tint(0)} {Tint(9)}
raviX__i_9 = raviX__i_0;
// MOV {1 Kint(0)} {Tint(10)}
raviX__i_10 = 1LL;
// SUBii {Tint(8), Tint(10)} {Tint(8)}
{ raviX__i_8 = intop(-, raviX__i_8, raviX__i_10); }
// BR {L6}
goto L6;
L5:
// MOV {local(x, 1)} {T(0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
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
 const TValue *src_reg = R(3);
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
L6:
// ADDii {Tint(8), Tint(10)} {Tint(8)}
{ raviX__i_8 = intop(+, raviX__i_8, raviX__i_10); }
// BR {L7}
goto L7;
L7:
// LTii {Tint(9), Tint(8)} {Tbool(11)}
{ raviX__i_11 = raviX__i_9 < raviX__i_8; }
// CBR {Tbool(11)} {L9, L8}
{ if (raviX__i_11 != 0) goto L9; else goto L8; }
L8:
// MOV {Tint(8)} {Tint(7)}
raviX__i_7 = raviX__i_8;
// TGETik {local(a, 0), Tint(7)} {T(0)}
{
 TValue *tab = R(0);
 TValue *key = &ival0; ival0.value_.i = raviX__i_7;
 TValue *dst = R(3);
 raviV_gettable_i(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETik {T(0), Tint(2)} {T(0)}
{
 TValue *tab = R(3);
 TValue *key = &ival0; ival0.value_.i = raviX__i_2;
 TValue *dst = R(3);
 luaV_gettable(L, tab, key, dst);
 base = ci->u.l.base;
}
// TOFLT {T(0)}
{
 TValue *ra = R(3);
 lua_Number n = 0;
 if (ttisnumber(ra)) { n = (ttisinteger(ra) ? (double) ivalue(ra) : fltvalue(ra)); setfltvalue(ra, n); }
 else {
  raviX__error_code = 1;
  goto Lraise_error;
 }
}
// MOV {T(0)} {Tflt(0)}
{
TValue *reg = R(3);
raviX__f_0 = fltvalue(reg);
}
// FAPUTfv {Tflt(0)} {local(xi, 2), Tint(7)}
{
 RaviArray *arr = arrvalue(R(2));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_7;
 lua_Number *iptr = (lua_Number *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = raviX__f_0;
} else {
 raviH_set_float(L, arr, ukey, raviX__f_0);
}
}
// BR {L6}
goto L6;
L9:
// BR {L2}
goto L2;
}
static int __ravifunc_3(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0, raviX__i_3 = 0, raviX__i_4 = 0, raviX__i_5 = 0, raviX__i_6 = 0, raviX__i_7 = 0, raviX__i_8 = 0, raviX__i_9 = 0, raviX__i_10 = 0, raviX__i_11 = 0, raviX__i_12 = 0, raviX__i_13 = 0, raviX__i_14 = 0, raviX__i_15 = 0, raviX__i_16 = 0, raviX__i_17 = 0;
lua_Number raviX__f_0 = 0, raviX__f_1 = 0, raviX__f_2 = 0, raviX__f_3 = 0, raviX__f_4 = 0;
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
// TOTABLE {local(a, 0)}
{
 TValue *ra = R(0);
 if (!ttisLtable(ra)) {
  raviX__error_code = 4;
  goto Lraise_error;
 }
}
// TOTABLE {local(b, 1)}
{
 TValue *ra = R(1);
 if (!ttisLtable(ra)) {
  raviX__error_code = 4;
  goto Lraise_error;
 }
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(7);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// TGETik {local(a, 0), 1 Kint(0)} {T(3)}
{
 TValue *tab = R(0);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *dst = R(10);
 raviV_gettable_i(L, tab, key, dst);
 base = ci->u.l.base;
}
// LEN {T(3)} {T(2)}
{
 TValue *len = R(9);
 TValue *obj = R(10);
 luaV_objlen(L, len, obj);
base = ci->u.l.base;
}
// TOINT {T(2)}
{
 TValue *ra = R(9);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOV {T(2)} {Tint(3)}
{
TValue *reg = R(9);
raviX__i_3 = ivalue(reg);
}
// LEN {local(b, 1)} {T(2)}
{
 TValue *len = R(9);
 TValue *obj = R(1);
 luaV_objlen(L, len, obj);
base = ci->u.l.base;
}
// EQ {Tint(3), T(2)} {T(1)}
{
 int result = 0;
 TValue *rb = &ival0; ival0.value_.i = raviX__i_3;
 TValue *rc = R(9);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(8), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(7) + 2;
{
 TValue *ra = R(7);
 int result = luaD_precall(L, ra, 1, 1);
 if (result) {
  if (result == 1 && 1 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// LEN {local(a, 0)} {T(0)}
{
 TValue *len = R(7);
 TValue *obj = R(0);
 luaV_objlen(L, len, obj);
base = ci->u.l.base;
}
// TGETik {local(a, 0), 1 Kint(0)} {T(2)}
{
 TValue *tab = R(0);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *dst = R(9);
 raviV_gettable_i(L, tab, key, dst);
 base = ci->u.l.base;
}
// LEN {T(2)} {T(1)}
{
 TValue *len = R(8);
 TValue *obj = R(9);
 luaV_objlen(L, len, obj);
base = ci->u.l.base;
}
// TGETik {local(b, 1), 1 Kint(0)} {T(3)}
{
 TValue *tab = R(1);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *dst = R(10);
 raviV_gettable_i(L, tab, key, dst);
 base = ci->u.l.base;
}
// LEN {T(3)} {T(2)}
{
 TValue *len = R(9);
 TValue *obj = R(10);
 luaV_objlen(L, len, obj);
base = ci->u.l.base;
}
// NEWTABLE {T(3)}
{
 TValue *ra = R(10);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// TOINT {T(0)}
{
 TValue *ra = R(7);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOVi {T(0)} {Tint(0)}
{
TValue *reg = R(7);
raviX__i_0 = ivalue(reg);
}
// TOINT {T(1)}
{
 TValue *ra = R(8);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOVi {T(1)} {Tint(1)}
{
TValue *reg = R(8);
raviX__i_1 = ivalue(reg);
}
// TOINT {T(2)}
{
 TValue *ra = R(9);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOVi {T(2)} {Tint(2)}
{
TValue *reg = R(9);
raviX__i_2 = ivalue(reg);
}
// MOV {T(3)} {local(x, 2)}
{
 const TValue *src_reg = R(10);
 TValue *dst_reg = R(2);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// GETsk {Upval(1, Proc%1, matrix), 'T' Ks(1)} {T(0)}
{
 TValue *tab = cl->upvals[1]->v;
 TValue *key = K(1);
 TValue *dst = R(7);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(b, 1)} {T(1)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(8);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(7) + 2;
{
 TValue *ra = R(7);
 int result = luaD_precall(L, ra, 1, 1);
 if (result) {
  if (result == 1 && 1 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// TOTABLE {T(0[0..])}
{
 TValue *ra = R(7);
 if (!ttisLtable(ra)) {
  raviX__error_code = 4;
  goto Lraise_error;
 }
}
// MOV {T(0[0..])} {local(c, 3)}
{
 const TValue *src_reg = R(7);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {1 Kint(0)} {Tint(4)}
raviX__i_4 = 1LL;
// MOV {Tint(0)} {Tint(5)}
raviX__i_5 = raviX__i_0;
// MOV {1 Kint(0)} {Tint(6)}
raviX__i_6 = 1LL;
// SUBii {Tint(4), Tint(6)} {Tint(4)}
{ raviX__i_4 = intop(-, raviX__i_4, raviX__i_6); }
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
// ADDii {Tint(4), Tint(6)} {Tint(4)}
{ raviX__i_4 = intop(+, raviX__i_4, raviX__i_6); }
// BR {L3}
goto L3;
L3:
// LTii {Tint(5), Tint(4)} {Tbool(7)}
{ raviX__i_7 = raviX__i_5 < raviX__i_4; }
// CBR {Tbool(7)} {L5, L4}
{ if (raviX__i_7 != 0) goto L5; else goto L4; }
L4:
// MOV {Tint(4)} {Tint(3)}
raviX__i_3 = raviX__i_4;
// LOADGLOBAL {Upval(_ENV), 'table' Ks(2)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(2);
 TValue *dst = R(7);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {T(0), 'numarray' Ks(3)} {T(0)}
{
 TValue *tab = R(7);
 TValue *key = K(3);
 TValue *dst = R(7);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// CALL {T(0), Tint(2), 0E0 Kflt(0)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(9);
 setfltvalue(dst_reg, 0E0 );
}
{
 TValue *dst_reg = R(8);
 setivalue(dst_reg, raviX__i_2);
}
 L->top = R(7) + 3;
{
 TValue *ra = R(7);
 int result = luaD_precall(L, ra, 1, 1);
 if (result) {
  if (result == 1 && 1 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// TOFARRAY {T(0[0..])}
{
 TValue *ra = R(7);
 if (!ttisfarray(ra)) {
  raviX__error_code = 3;
  goto Lraise_error;
 }
}
// MOV {T(0[0..])} {local(xi, 4)}
{
 const TValue *src_reg = R(7);
 TValue *dst_reg = R(4);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(xi, 4)} {T(0)}
{
 const TValue *src_reg = R(4);
 TValue *dst_reg = R(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// TPUTik {T(0)} {local(x, 2), Tint(3)}
{
 TValue *tab = R(2);
 TValue *key = &ival0; ival0.value_.i = raviX__i_3;
 TValue *src = R(7);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// MOV {1 Kint(0)} {Tint(9)}
raviX__i_9 = 1LL;
// MOV {Tint(2)} {Tint(10)}
raviX__i_10 = raviX__i_2;
// MOV {1 Kint(0)} {Tint(11)}
raviX__i_11 = 1LL;
// SUBii {Tint(9), Tint(11)} {Tint(9)}
{ raviX__i_9 = intop(-, raviX__i_9, raviX__i_11); }
// BR {L6}
goto L6;
L5:
// MOV {local(x, 2)} {T(0)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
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
 const TValue *src_reg = R(7);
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
L6:
// ADDii {Tint(9), Tint(11)} {Tint(9)}
{ raviX__i_9 = intop(+, raviX__i_9, raviX__i_11); }
// BR {L7}
goto L7;
L7:
// LTii {Tint(10), Tint(9)} {Tbool(12)}
{ raviX__i_12 = raviX__i_10 < raviX__i_9; }
// CBR {Tbool(12)} {L9, L8}
{ if (raviX__i_12 != 0) goto L9; else goto L8; }
L8:
// MOV {Tint(9)} {Tint(8)}
raviX__i_8 = raviX__i_9;
// TGETik {local(a, 0), Tint(3)} {T(0)}
{
 TValue *tab = R(0);
 TValue *key = &ival0; ival0.value_.i = raviX__i_3;
 TValue *dst = R(7);
 raviV_gettable_i(L, tab, key, dst);
 base = ci->u.l.base;
}
// TOFARRAY {T(0)}
{
 TValue *ra = R(7);
 if (!ttisfarray(ra)) {
  raviX__error_code = 3;
  goto Lraise_error;
 }
}
// TGETik {local(c, 3), Tint(8)} {T(1)}
{
 TValue *tab = R(3);
 TValue *key = &ival0; ival0.value_.i = raviX__i_8;
 TValue *dst = R(8);
 raviV_gettable_i(L, tab, key, dst);
 base = ci->u.l.base;
}
// TOFARRAY {T(1)}
{
 TValue *ra = R(8);
 if (!ttisfarray(ra)) {
  raviX__error_code = 3;
  goto Lraise_error;
 }
}
// MOVf {0E0 Kflt(0)} {Tflt(0)}
raviX__f_0 = 0E0;
// MOV {T(0)} {local(ai, 5)}
{
 const TValue *src_reg = R(7);
 TValue *dst_reg = R(5);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {T(1)} {local(cj, 6)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {1 Kint(0)} {Tint(14)}
raviX__i_14 = 1LL;
// MOV {Tint(1)} {Tint(15)}
raviX__i_15 = raviX__i_1;
// MOV {1 Kint(0)} {Tint(16)}
raviX__i_16 = 1LL;
// SUBii {Tint(14), Tint(16)} {Tint(14)}
{ raviX__i_14 = intop(-, raviX__i_14, raviX__i_16); }
// BR {L10}
goto L10;
L9:
// BR {L2}
goto L2;
L10:
// ADDii {Tint(14), Tint(16)} {Tint(14)}
{ raviX__i_14 = intop(+, raviX__i_14, raviX__i_16); }
// BR {L11}
goto L11;
L11:
// LTii {Tint(15), Tint(14)} {Tbool(17)}
{ raviX__i_17 = raviX__i_15 < raviX__i_14; }
// CBR {Tbool(17)} {L13, L12}
{ if (raviX__i_17 != 0) goto L13; else goto L12; }
L12:
// MOV {Tint(14)} {Tint(13)}
raviX__i_13 = raviX__i_14;
// FAGETik {local(ai, 5), Tint(13)} {Tflt(3)}
{
 RaviArray *arr = arrvalue(R(5));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_13;
 if (ukey >= (lua_Unsigned)(arr->len)) goto Lbounds_error;
 lua_Number *iptr = (lua_Number *)arr->data;
 raviX__f_3 = iptr[ukey];
}
// FAGETik {local(cj, 6), Tint(13)} {Tflt(4)}
{
 RaviArray *arr = arrvalue(R(6));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_13;
 if (ukey >= (lua_Unsigned)(arr->len)) goto Lbounds_error;
 lua_Number *iptr = (lua_Number *)arr->data;
 raviX__f_4 = iptr[ukey];
}
// MULff {Tflt(3), Tflt(4)} {Tflt(2)}
{ raviX__f_2 = raviX__f_3 * raviX__f_4; }
// ADDff {Tflt(0), Tflt(2)} {Tflt(1)}
{ raviX__f_1 = raviX__f_0 + raviX__f_2; }
// MOVf {Tflt(1)} {Tflt(0)}
raviX__f_0 = raviX__f_1;
// BR {L10}
goto L10;
L13:
// FAPUTfv {Tflt(0)} {local(xi, 4), Tint(8)}
{
 RaviArray *arr = arrvalue(R(4));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_8;
 lua_Number *iptr = (lua_Number *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = raviX__f_0;
} else {
 raviH_set_float(L, arr, ukey, raviX__f_0);
}
}
// BR {L6}
goto L6;
}
static int __ravifunc_4(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0, raviX__i_3 = 0, raviX__i_4 = 0, raviX__i_5 = 0, raviX__i_6 = 0, raviX__i_7 = 0, raviX__i_8 = 0, raviX__i_9 = 0, raviX__i_10 = 0, raviX__i_11 = 0;
lua_Number raviX__f_0 = 0, raviX__f_1 = 0, raviX__f_2 = 0;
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
// TOINT {local(n, 0)}
{
 TValue *ra = R(0);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// NEWTABLE {T(0)}
{
 TValue *ra = R(3);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// DIVfi {1E0 Kflt(0), local(n, 0)} {Tflt(2)}
{ raviX__f_2 = 1E0 / ((lua_Number)(ivalue(R(0)))); }
// DIVfi {Tflt(2), local(n, 0)} {Tflt(1)}
{ raviX__f_1 = raviX__f_2 / ((lua_Number)(ivalue(R(0)))); }
// MOV {T(0)} {local(a, 1)}
{
 const TValue *src_reg = R(3);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOVf {Tflt(1)} {Tflt(0)}
raviX__f_0 = raviX__f_1;
// MOV {1 Kint(0)} {Tint(1)}
raviX__i_1 = 1LL;
// MOV {local(n, 0)} {Tint(2)}
{
TValue *reg = R(0);
raviX__i_2 = ivalue(reg);
}
// MOV {1 Kint(0)} {Tint(3)}
raviX__i_3 = 1LL;
// SUBii {Tint(1), Tint(3)} {Tint(1)}
{ raviX__i_1 = intop(-, raviX__i_1, raviX__i_3); }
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
// ADDii {Tint(1), Tint(3)} {Tint(1)}
{ raviX__i_1 = intop(+, raviX__i_1, raviX__i_3); }
// BR {L3}
goto L3;
L3:
// LTii {Tint(2), Tint(1)} {Tbool(4)}
{ raviX__i_4 = raviX__i_2 < raviX__i_1; }
// CBR {Tbool(4)} {L5, L4}
{ if (raviX__i_4 != 0) goto L5; else goto L4; }
L4:
// MOV {Tint(1)} {Tint(0)}
raviX__i_0 = raviX__i_1;
// LOADGLOBAL {Upval(_ENV), 'table' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(3);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {T(0), 'numarray' Ks(1)} {T(0)}
{
 TValue *tab = R(3);
 TValue *key = K(1);
 TValue *dst = R(3);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(n, 0)} {Tint(5)}
{
TValue *reg = R(0);
raviX__i_5 = ivalue(reg);
}
// CALL {T(0), Tint(5), 0E0 Kflt(1)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(5);
 setfltvalue(dst_reg, 0E0 );
}
{
 TValue *dst_reg = R(4);
 setivalue(dst_reg, raviX__i_5);
}
 L->top = R(3) + 3;
{
 TValue *ra = R(3);
 int result = luaD_precall(L, ra, 1, 1);
 if (result) {
  if (result == 1 && 1 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// TOFARRAY {T(0[0..])}
{
 TValue *ra = R(3);
 if (!ttisfarray(ra)) {
  raviX__error_code = 3;
  goto Lraise_error;
 }
}
// MOV {T(0[0..])} {local(ai, 2)}
{
 const TValue *src_reg = R(3);
 TValue *dst_reg = R(2);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(ai, 2)} {T(0)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// TPUTik {T(0)} {local(a, 1), Tint(0)}
{
 TValue *tab = R(1);
 TValue *key = &ival0; ival0.value_.i = raviX__i_0;
 TValue *src = R(3);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// MOV {1 Kint(0)} {Tint(6)}
raviX__i_6 = 1LL;
// MOV {local(n, 0)} {Tint(7)}
{
TValue *reg = R(0);
raviX__i_7 = ivalue(reg);
}
// MOV {1 Kint(0)} {Tint(8)}
raviX__i_8 = 1LL;
// SUBii {Tint(6), Tint(8)} {Tint(6)}
{ raviX__i_6 = intop(-, raviX__i_6, raviX__i_8); }
// BR {L6}
goto L6;
L5:
// MOV {local(a, 1)} {T(0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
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
 const TValue *src_reg = R(3);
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
L6:
// ADDii {Tint(6), Tint(8)} {Tint(6)}
{ raviX__i_6 = intop(+, raviX__i_6, raviX__i_8); }
// BR {L7}
goto L7;
L7:
// LTii {Tint(7), Tint(6)} {Tbool(9)}
{ raviX__i_9 = raviX__i_7 < raviX__i_6; }
// CBR {Tbool(9)} {L9, L8}
{ if (raviX__i_9 != 0) goto L9; else goto L8; }
L8:
// MOV {Tint(6)} {Tint(5)}
raviX__i_5 = raviX__i_6;
// SUBii {Tint(0), Tint(5)} {Tint(10)}
{ raviX__i_10 = intop(-, raviX__i_0, raviX__i_5); }
// MULfi {Tflt(0), Tint(10)} {Tflt(2)}
{ raviX__f_2 = raviX__f_0 * ((lua_Number)(raviX__i_10)); }
// ADDii {Tint(0), Tint(5)} {Tint(11)}
{ raviX__i_11 = intop(+, raviX__i_0, raviX__i_5); }
// SUBii {Tint(11), 2 Kint(1)} {Tint(10)}
{ raviX__i_10 = intop(-, raviX__i_11, 2LL); }
// MULfi {Tflt(2), Tint(10)} {Tflt(1)}
{ raviX__f_1 = raviX__f_2 * ((lua_Number)(raviX__i_10)); }
// FAPUTfv {Tflt(1)} {local(ai, 2), Tint(5)}
{
 RaviArray *arr = arrvalue(R(2));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_5;
 lua_Number *iptr = (lua_Number *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = raviX__f_1;
} else {
 raviH_set_float(L, arr, ukey, raviX__f_1);
}
}
// BR {L6}
goto L6;
L9:
// BR {L2}
goto L2;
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
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 3, TValue);
 f->sizek = 3;
 for (int i = 0; i < 3; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "mul", 3));
 }
 {
  TValue *o = &f->k[2];
  setsvalue2n(L, o, luaS_newlstr(L, "gen", 3));
 }
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "T", 1));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 1;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 f->p = luaM_newvector(L, 3, Proto *);
 f->sizep = 3;
 for (int i = 0; i < 3; i++)
   f->p[i] = NULL;
 f->p[0] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[0];
 f->ravi_jit.jit_function = __ravifunc_2;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 6;
 f->k = luaM_newvector(L, 2, TValue);
 f->sizek = 2;
 for (int i = 0; i < 2; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "numarray", 8));
 }
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "table", 5));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 0;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 f = parent;
}
 f->p[1] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[1];
 f->ravi_jit.jit_function = __ravifunc_3;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 11;
 f->k = luaM_newvector(L, 4, TValue);
 f->sizek = 4;
 for (int i = 0; i < 4; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "assert", 6));
 }
 {
  TValue *o = &f->k[3];
  setsvalue2n(L, o, luaS_newlstr(L, "numarray", 8));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "T", 1));
 }
 {
  TValue *o = &f->k[2];
  setsvalue2n(L, o, luaS_newlstr(L, "table", 5));
 }
 f->upvalues = luaM_newvector(L, 2, Upvaldesc);
 f->sizeupvalues = 2;
 f->upvalues[0].instack = 0;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 f->upvalues[1].instack = 1;
 f->upvalues[1].idx = 0;
 f->upvalues[1].name = NULL; // matrix
 f->upvalues[1].usertype = NULL;
 f->upvalues[1].ravi_type = -1;
 f = parent;
}
 f->p[2] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[2];
 f->ravi_jit.jit_function = __ravifunc_4;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 4;
 f->k = luaM_newvector(L, 2, TValue);
 f->sizek = 2;
 for (int i = 0; i < 2; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "table", 5));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "numarray", 8));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 0;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 f = parent;
}
 return cl;
}
==== 1 chunks compiled
