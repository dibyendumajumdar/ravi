==== chunk 1
static int __ravifunc_1(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0, raviX__i_3 = 0, raviX__i_4 = 0, raviX__i_5 = 0, raviX__i_6 = 0, raviX__i_7 = 0;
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
// LOADGLOBAL {Upval(_ENV), 'table' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {T(0), 'intarray' Ks(1)} {T(0)}
{
 TValue *tab = R(1);
 TValue *key = K(1);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// CALL {T(0), 11 Kint(0)} {T(0..), 1 Kint(1)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(2);
 setivalue(dst_reg, 11LL);
}
 L->top = R(1) + 2;
{
 TValue *ra = R(1);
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
// TOIARRAY {T(0[0..])}
{
 TValue *ra = R(1);
 if (!ttisiarray(ra)) {
  raviX__error_code = 2;
  goto Lraise_error;
 }
}
// MOV {T(0[0..])} {local(arr, 0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// IAPUTiv {10 Kint(3)} {local(arr, 0), 0 Kint(2)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) 0LL;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = 10LL;
} else {
 raviH_set_int(L, arr, ukey, 10LL);
}
}
// IAPUTiv {2 Kint(5)} {local(arr, 0), 4 Kint(4)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) 4LL;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = 2LL;
} else {
 raviH_set_int(L, arr, ukey, 2LL);
}
}
// IAPUTiv {6 Kint(6)} {local(arr, 0), 11 Kint(0)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) 11LL;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = 6LL;
} else {
 raviH_set_int(L, arr, ukey, 6LL);
}
}
// MOVi {0 Kint(2)} {Tint(0)}
raviX__i_0 = 0LL;
// MOV {0 Kint(2)} {Tint(2)}
raviX__i_2 = 0LL;
// MOV {11 Kint(0)} {Tint(3)}
raviX__i_3 = 11LL;
// MOV {1 Kint(1)} {Tint(4)}
raviX__i_4 = 1LL;
// SUBii {Tint(2), Tint(4)} {Tint(2)}
{ raviX__i_2 = intop(-, raviX__i_2, raviX__i_4); }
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
// ADDii {Tint(2), Tint(4)} {Tint(2)}
{ raviX__i_2 = intop(+, raviX__i_2, raviX__i_4); }
// BR {L3}
goto L3;
L3:
// LTii {Tint(3), Tint(2)} {Tbool(5)}
{ raviX__i_5 = raviX__i_3 < raviX__i_2; }
// CBR {Tbool(5)} {L5, L4}
{ if (raviX__i_5 != 0) goto L5; else goto L4; }
L4:
// MOV {Tint(2)} {Tint(1)}
raviX__i_1 = raviX__i_2;
// LOADGLOBAL {Upval(_ENV), 'print' Ks(2)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(2);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// IAGETik {local(arr, 0), Tint(1)} {Tint(6)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_1;
 if (ukey >= (lua_Unsigned)(arr->len)) goto Lbounds_error;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 raviX__i_6 = iptr[ukey];
}
// CALL {T(0), Tint(6)} {T(0..), 1 Kint(1)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(2);
 setivalue(dst_reg, raviX__i_6);
}
 L->top = R(1) + 2;
{
 TValue *ra = R(1);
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
// IAGETik {local(arr, 0), Tint(1)} {Tint(7)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_1;
 if (ukey >= (lua_Unsigned)(arr->len)) goto Lbounds_error;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 raviX__i_7 = iptr[ukey];
}
// ADDii {Tint(0), Tint(7)} {Tint(6)}
{ raviX__i_6 = intop(+, raviX__i_0, raviX__i_7); }
// MOVi {Tint(6)} {Tint(0)}
raviX__i_0 = raviX__i_6;
// BR {L2}
goto L2;
L5:
// MOV {local(arr, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// RET {Tint(0), T(0)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 2;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 TValue *dst_reg = S(0);
 setivalue(dst_reg, raviX__i_0);
}
 }
 j++;
 if (1 < available) {
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = S(1);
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
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 3, TValue);
 f->sizek = 3;
 for (int i = 0; i < 3; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "table", 5));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "intarray", 8));
 }
 {
  TValue *o = &f->k[2];
  setsvalue2n(L, o, luaS_newlstr(L, "print", 5));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 1;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 return cl;
}
==== 1 chunks compiled
