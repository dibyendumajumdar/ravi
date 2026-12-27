==== chunk 1
static int __ravifunc_1(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0, raviX__i_3 = 0, raviX__i_4 = 0, raviX__i_5 = 0, raviX__i_6 = 0;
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
// MOVi {0 Kint(2)} {Tint(4)}
raviX__i_4 = 0LL;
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
// LEii {Tint(4), 100000 Kint(3)} {Tbool(5)}
{ raviX__i_5 = raviX__i_4 <= 100000LL; }
// CBR {Tbool(5)} {L3, L4}
{ if (raviX__i_5 != 0) goto L3; else goto L4; }
L3:
// MOVi {0 Kint(2)} {Tint(3)}
raviX__i_3 = 0LL;
// MOVi {0 Kint(2)} {Tint(0)}
raviX__i_0 = 0LL;
// BR {L5}
goto L5;
L4:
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
L5:
// LEii {Tint(0), 8190 Kint(0)} {Tbool(5)}
{ raviX__i_5 = raviX__i_0 <= 8190LL; }
// CBR {Tbool(5)} {L6, L7}
{ if (raviX__i_5 != 0) goto L6; else goto L7; }
L6:
// IAPUTiv {1 Kint(1)} {local(flags, 0), Tint(0)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_0;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = 1LL;
} else {
 raviH_set_int(L, arr, ukey, 1LL);
}
}
// ADDii {Tint(0), 1 Kint(1)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_0, 1LL); }
// MOVi {Tint(5)} {Tint(0)}
raviX__i_0 = raviX__i_5;
// BR {L5}
goto L5;
L7:
// MOVi {0 Kint(2)} {Tint(0)}
raviX__i_0 = 0LL;
// BR {L8}
goto L8;
L8:
// LEii {Tint(0), 8190 Kint(0)} {Tbool(5)}
{ raviX__i_5 = raviX__i_0 <= 8190LL; }
// CBR {Tbool(5)} {L9, L10}
{ if (raviX__i_5 != 0) goto L9; else goto L10; }
L9:
// BR {L11}
goto L11;
L10:
// ADDii {Tint(4), 1 Kint(1)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_4, 1LL); }
// MOVi {Tint(5)} {Tint(4)}
raviX__i_4 = raviX__i_5;
// BR {L2}
goto L2;
L11:
// IAGETik {local(flags, 0), Tint(0)} {Tint(6)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_0;
 if (ukey >= (lua_Unsigned)(arr->len)) goto Lbounds_error;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 raviX__i_6 = iptr[ukey];
}
// EQii {Tint(6), 1 Kint(1)} {Tbool(5)}
{ raviX__i_5 = raviX__i_6 == 1LL; }
// CBR {Tbool(5)} {L12, L13}
{ if (raviX__i_5 != 0) goto L12; else goto L13; }
L12:
// ADDii {Tint(0), Tint(0)} {Tint(6)}
{ raviX__i_6 = intop(+, raviX__i_0, raviX__i_0); }
// ADDii {Tint(6), 3 Kint(4)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_6, 3LL); }
// MOVi {Tint(5)} {Tint(2)}
raviX__i_2 = raviX__i_5;
// ADDii {Tint(0), Tint(2)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_0, raviX__i_2); }
// MOVi {Tint(5)} {Tint(1)}
raviX__i_1 = raviX__i_5;
// BR {L14}
goto L14;
L13:
// ADDii {Tint(0), 1 Kint(1)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_0, 1LL); }
// MOVi {Tint(5)} {Tint(0)}
raviX__i_0 = raviX__i_5;
// BR {L8}
goto L8;
L14:
// LEii {Tint(1), 8190 Kint(0)} {Tbool(5)}
{ raviX__i_5 = raviX__i_1 <= 8190LL; }
// CBR {Tbool(5)} {L15, L16}
{ if (raviX__i_5 != 0) goto L15; else goto L16; }
L15:
// IAPUTiv {0 Kint(2)} {local(flags, 0), Tint(1)}
{
 RaviArray *arr = arrvalue(R(0));
 lua_Unsigned ukey = (lua_Unsigned) raviX__i_1;
 lua_Integer *iptr = (lua_Integer *)arr->data;
 if (ukey < (lua_Unsigned)(arr->len)) {
 iptr[ukey] = 0LL;
} else {
 raviH_set_int(L, arr, ukey, 0LL);
}
}
// ADDii {Tint(1), Tint(2)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_1, raviX__i_2); }
// MOVi {Tint(5)} {Tint(1)}
raviX__i_1 = raviX__i_5;
// BR {L14}
goto L14;
L16:
// ADDii {Tint(3), 1 Kint(1)} {Tint(5)}
{ raviX__i_5 = intop(+, raviX__i_3, 1LL); }
// MOVi {Tint(5)} {Tint(3)}
raviX__i_3 = raviX__i_5;
// BR {L13}
goto L13;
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
