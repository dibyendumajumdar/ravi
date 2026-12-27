==== chunk 1
static int __ravifunc_1(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0, raviX__i_3 = 0, raviX__i_4 = 0, raviX__i_5 = 0, raviX__i_6 = 0, raviX__i_7 = 0, raviX__i_8 = 0, raviX__i_9 = 0, raviX__i_10 = 0, raviX__i_11 = 0, raviX__i_12 = 0, raviX__i_13 = 0, raviX__i_14 = 0, raviX__i_15 = 0, raviX__i_16 = 0, raviX__i_17 = 0, raviX__i_18 = 0, raviX__i_19 = 0, raviX__i_20 = 0;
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
// INIT {Tint(0)}
raviX__i_0 = 0LL;
// INIT {Tint(1)}
raviX__i_1 = 0LL;
// INIT {Tint(2)}
raviX__i_2 = 0LL;
// INIT {Tint(3)}
raviX__i_3 = 0LL;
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
// CALL {T(0), 8190 Kint(0)} {T(0..), 1 Kint(1)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(2);
 setivalue(dst_reg, 8190LL);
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
// MOV {T(0[0..])} {local(flags, 0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {0 Kint(2)} {Tint(5)}
raviX__i_5 = 0LL;
// MOV {100000 Kint(3)} {Tint(6)}
raviX__i_6 = 100000LL;
// MOV {1 Kint(1)} {Tint(7)}
raviX__i_7 = 1LL;
// SUBii {Tint(5), Tint(7)} {Tint(5)}
{ raviX__i_5 = intop(-, raviX__i_5, raviX__i_7); }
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
// ADDii {Tint(5), Tint(7)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_5, raviX__i_7); }
// BR {L3}
goto L3;
L3:
// LTii {Tint(6), Tint(5)} {Tbool(8)}
{ raviX__i_8 = raviX__i_6 < raviX__i_5; }
// CBR {Tbool(8)} {L5, L4}
{ if (raviX__i_8 != 0) goto L5; else goto L4; }
L4:
// MOV {Tint(5)} {Tint(4)}
raviX__i_4 = raviX__i_5;
// MOVi {0 Kint(2)} {Tint(3)}
raviX__i_3 = 0LL;
// MOV {0 Kint(2)} {Tint(10)}
raviX__i_10 = 0LL;
// MOV {8190 Kint(0)} {Tint(11)}
raviX__i_11 = 8190LL;
// MOV {1 Kint(1)} {Tint(12)}
raviX__i_12 = 1LL;
// SUBii {Tint(10), Tint(12)} {Tint(10)}
{ raviX__i_10 = intop(-, raviX__i_10, raviX__i_12); }
// BR {L6}
goto L6;
L5:
// RET {Tint(3)} {L1}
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
 setivalue(dst_reg, raviX__i_3);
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
// ADDii {Tint(10), Tint(12)} {Tint(10)}
{ raviX__i_10 = intop(+, raviX__i_10, raviX__i_12); }
// BR {L7}
goto L7;
L7:
// LTii {Tint(11), Tint(10)} {Tbool(13)}
{ raviX__i_13 = raviX__i_11 < raviX__i_10; }
// CBR {Tbool(13)} {L9, L8}
{ if (raviX__i_13 != 0) goto L9; else goto L8; }
L8:
// MOV {Tint(10)} {Tint(9)}
raviX__i_9 = raviX__i_10;
// IAPUTiv {1 Kint(1)} {local(flags, 0), Tint(9)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_9;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = 1LL;
} else {
 raviH_set_int(L, arr, ukey, 1LL);
}
}
// BR {L6}
goto L6;
L9:
// MOV {0 Kint(2)} {Tint(10)}
raviX__i_10 = 0LL;
// MOV {8190 Kint(0)} {Tint(11)}
raviX__i_11 = 8190LL;
// MOV {1 Kint(1)} {Tint(12)}
raviX__i_12 = 1LL;
// SUBii {Tint(10), Tint(12)} {Tint(10)}
{ raviX__i_10 = intop(-, raviX__i_10, raviX__i_12); }
// BR {L10}
goto L10;
L10:
// ADDii {Tint(10), Tint(12)} {Tint(10)}
{ raviX__i_10 = intop(+, raviX__i_10, raviX__i_12); }
// BR {L11}
goto L11;
L11:
// LTii {Tint(11), Tint(10)} {Tbool(13)}
{ raviX__i_13 = raviX__i_11 < raviX__i_10; }
// CBR {Tbool(13)} {L13, L12}
{ if (raviX__i_13 != 0) goto L13; else goto L12; }
L12:
// MOV {Tint(10)} {Tint(9)}
raviX__i_9 = raviX__i_10;
// BR {L14}
goto L14;
L13:
// BR {L2}
goto L2;
L14:
// IAGETik {local(flags, 0), Tint(9)} {Tint(15)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_9;
 if (ukey >= (lua_Unsigned)(arr->len)) goto Lbounds_error;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 raviX__i_15 = iptr[ukey];
}
// EQii {Tint(15), 1 Kint(1)} {Tbool(14)}
{ raviX__i_14 = raviX__i_15 == 1LL; }
// CBR {Tbool(14)} {L15, L16}
{ if (raviX__i_14 != 0) goto L15; else goto L16; }
L15:
// ADDii {Tint(9), Tint(9)} {Tint(15)}
{ raviX__i_15 = intop(+, raviX__i_9, raviX__i_9); }
// ADDii {Tint(15), 3 Kint(4)} {Tint(14)}
{ raviX__i_14 = intop(+, raviX__i_15, 3LL); }
// MOVi {Tint(14)} {Tint(2)}
raviX__i_2 = raviX__i_14;
// ADDii {Tint(9), Tint(2)} {Tint(20)}
{ raviX__i_20 = intop(+, raviX__i_9, raviX__i_2); }
// MOV {Tint(20)} {Tint(15)}
raviX__i_15 = raviX__i_20;
// MOV {8190 Kint(0)} {Tint(16)}
raviX__i_16 = 8190LL;
// MOV {Tint(2)} {Tint(17)}
raviX__i_17 = raviX__i_2;
// LTii {0 Kint(2), Tint(17)} {Tbool(18)}
{ raviX__i_18 = 0LL < raviX__i_17; }
// SUBii {Tint(15), Tint(17)} {Tint(15)}
{ raviX__i_15 = intop(-, raviX__i_15, raviX__i_17); }
// BR {L17}
goto L17;
L16:
// BR {L10}
goto L10;
L17:
// ADDii {Tint(15), Tint(17)} {Tint(15)}
{ raviX__i_15 = intop(+, raviX__i_15, raviX__i_17); }
// CBR {Tbool(18)} {L18, L19}
{ if (raviX__i_18 != 0) goto L18; else goto L19; }
L18:
// LTii {Tint(16), Tint(15)} {Tbool(19)}
{ raviX__i_19 = raviX__i_16 < raviX__i_15; }
// CBR {Tbool(19)} {L21, L20}
{ if (raviX__i_19 != 0) goto L21; else goto L20; }
L19:
// LTii {Tint(15), Tint(16)} {Tbool(19)}
{ raviX__i_19 = raviX__i_15 < raviX__i_16; }
// CBR {Tbool(19)} {L21, L20}
{ if (raviX__i_19 != 0) goto L21; else goto L20; }
L20:
// MOV {Tint(15)} {Tint(14)}
raviX__i_14 = raviX__i_15;
// IAPUTiv {0 Kint(2)} {local(flags, 0), Tint(14)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_14;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = 0LL;
} else {
 raviH_set_int(L, arr, ukey, 0LL);
}
}
// BR {L17}
goto L17;
L21:
// ADDii {Tint(3), 1 Kint(1)} {Tint(14)}
{ raviX__i_14 = intop(+, raviX__i_3, 1LL); }
// MOVi {Tint(14)} {Tint(3)}
raviX__i_3 = raviX__i_14;
// BR {L16}
goto L16;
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
  setsvalue2n(L, o, luaS_newlstr(L, "intarray", 8));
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
