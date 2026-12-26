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
// STOREGLOBAL {T(0)} {Upval(_ENV), 'z' Ks(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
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
 TValue *ra = R(7);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// TPUTik {'Sunday' Ks(0)} {T(0), 1 Kint(0)}
{
 TValue *tab = R(7);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *src = K(0);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// TPUTik {'Monday' Ks(1)} {T(0), 2 Kint(1)}
{
 TValue *tab = R(7);
 TValue *key = &ival0; ival0.value_.i = 2LL;
 TValue *src = K(1);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// TPUTik {'Tuesday' Ks(2)} {T(0), 3 Kint(2)}
{
 TValue *tab = R(7);
 TValue *key = &ival0; ival0.value_.i = 3LL;
 TValue *src = K(2);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// TPUTik {'Wednesday' Ks(3)} {T(0), 4 Kint(3)}
{
 TValue *tab = R(7);
 TValue *key = &ival0; ival0.value_.i = 4LL;
 TValue *src = K(3);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// TPUTik {'Thursday' Ks(4)} {T(0), 5 Kint(4)}
{
 TValue *tab = R(7);
 TValue *key = &ival0; ival0.value_.i = 5LL;
 TValue *src = K(4);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// TPUTik {'Friday' Ks(5)} {T(0), 6 Kint(5)}
{
 TValue *tab = R(7);
 TValue *key = &ival0; ival0.value_.i = 6LL;
 TValue *src = K(5);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// TPUTik {'Saturda' Ks(6)} {T(0), 7 Kint(6)}
{
 TValue *tab = R(7);
 TValue *key = &ival0; ival0.value_.i = 7LL;
 TValue *src = K(6);
 raviV_settable_i(L, tab, key, src);
 base = ci->u.l.base;
}
// MOV {T(0)} {local(days, 0)}
{
 const TValue *src_reg = R(7);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {'' Ks(7)} {local(t, 1)}
{
 TValue *dst_reg = R(1);
 TValue *src_reg = K(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
// LOADGLOBAL {Upval(_ENV), 'pairs' Ks(8)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(8);
 TValue *dst = R(7);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(days, 0)} {T(1)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(8);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0), T(1)} {T(0..), 3 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(7) + 2;
{
 TValue *ra = R(7);
 int result = luaD_precall(L, ra, 3, 1);
 if (result) {
  if (result == 1 && 3 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// MOV {T(0[0..])} {local((for_f), 2)}
{
 const TValue *src_reg = R(7);
 TValue *dst_reg = R(2);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {T(1[0..])} {local((for_s), 3)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {T(2[0..])} {local((for_var), 4)}
{
 const TValue *src_reg = R(9);
 TValue *dst_reg = R(4);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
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
// CBR {true} {L3, L4}
goto L3;
L3:
// MOV {local((for_f), 2)} {T(0)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local((for_s), 3)} {T(1)}
{
 const TValue *src_reg = R(3);
 TValue *dst_reg = R(8);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local((for_var), 4)} {T(2)}
{
 const TValue *src_reg = R(4);
 TValue *dst_reg = R(9);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0), T(1), T(2)} {T(0..), 2 Kint(1)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
 L->top = R(7) + 3;
{
 TValue *ra = R(7);
 int result = luaD_precall(L, ra, 2, 1);
 if (result) {
  if (result == 1 && 2 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// MOV {T(0[0..])} {local(k, 5)}
{
 const TValue *src_reg = R(7);
 TValue *dst_reg = R(5);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {T(1[0..])} {local(v, 6)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L5}
goto L5;
L4:
// MOV {local(t, 1)} {T(0)}
{
 const TValue *src_reg = R(1);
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
L5:
// EQ {local(k, 5), nil} {T(0)}
{
 int result = 0;
 TValue *rb = R(5);
 TValue *rc = &nilval;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(7), result != 0);
}
// CBR {T(0)} {L6, L7}
{
const TValue *src_reg = R(7);
if (!l_isfalse(src_reg)) goto L6;
else goto L7;
}
L6:
// BR {L4}
goto L4;
L7:
// MOV {local(k, 5)} {T(0)}
{
 const TValue *src_reg = R(5);
 TValue *dst_reg = R(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {T(0)} {local((for_var), 4)}
{
 const TValue *src_reg = R(7);
 TValue *dst_reg = R(4);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(t, 1)} {T(1)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(8);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(v, 6)} {T(2)}
{
 const TValue *src_reg = R(6);
 TValue *dst_reg = R(9);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CONCAT {T(1), T(2)} {T(0)}
 if (stackoverflow(L,2)) { luaD_growstack(L, 2); base = ci->u.l.base; }
{
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(10);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
{
 const TValue *src_reg = R(9);
 TValue *dst_reg = R(11);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
 L->top = R(10) + 2;
 luaV_concat(L, 2);
 base = ci->u.l.base;
 L->top = ci->top;
{
 const TValue *src_reg = R(10);
 TValue *dst_reg = R(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
}
// MOV {T(0)} {local(t, 1)}
{
 const TValue *src_reg = R(7);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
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
 f->maxstacksize = 1;
 f->k = luaM_newvector(L, 1, TValue);
 f->sizek = 1;
 for (int i = 0; i < 1; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "z", 1));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 1;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 f->p = luaM_newvector(L, 1, Proto *);
 f->sizep = 1;
 for (int i = 0; i < 1; i++)
   f->p[i] = NULL;
 f->p[0] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[0];
 f->ravi_jit.jit_function = __ravifunc_2;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 0;
 f->is_vararg = 0;
 f->maxstacksize = 10;
 f->k = luaM_newvector(L, 9, TValue);
 f->sizek = 9;
 for (int i = 0; i < 9; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[5];
  setsvalue2n(L, o, luaS_newlstr(L, "Friday", 6));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "Monday", 6));
 }
 {
  TValue *o = &f->k[3];
  setsvalue2n(L, o, luaS_newlstr(L, "Wednesday", 9));
 }
 {
  TValue *o = &f->k[8];
  setsvalue2n(L, o, luaS_newlstr(L, "pairs", 5));
 }
 {
  TValue *o = &f->k[2];
  setsvalue2n(L, o, luaS_newlstr(L, "Tuesday", 7));
 }
 {
  TValue *o = &f->k[6];
  setsvalue2n(L, o, luaS_newlstr(L, "Saturda", 7));
 }
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "Sunday", 6));
 }
 {
  TValue *o = &f->k[7];
  setsvalue2n(L, o, luaS_newlstr(L, "", 0));
 }
 {
  TValue *o = &f->k[4];
  setsvalue2n(L, o, luaS_newlstr(L, "Thursday", 8));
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
