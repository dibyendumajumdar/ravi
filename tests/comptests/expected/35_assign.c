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
// LOADGLOBAL {Upval(_ENV), 'x' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(0);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'y' Ks(1)} {T(1)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(1);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'z' Ks(4)} {T(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(4);
 TValue *dst = R(2);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// CALL {T(2)} {T(2..), 3 Kint(1)}
 if (stackoverflow(L,2)) { luaD_growstack(L, 2); base = ci->u.l.base; }
 L->top = R(2) + 1;
{
 TValue *ra = R(2);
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
// PUTik {1 Kint(0)} {T(0), 1 Kint(0)}
{
 TValue *tab = R(0);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *src = &ival1; ival1.value_.i = 1LL;
 luaV_settable(L, tab, key, src);
 base = ci->u.l.base;
}
// PUTik {T(2[2..])} {T(1), 1 Kint(0)}
{
 TValue *tab = R(1);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *src = R(2);
 luaV_settable(L, tab, key, src);
 base = ci->u.l.base;
}
// STOREGLOBAL {T(3[2..])} {Upval(_ENV), 'c' Ks(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(2);
 TValue *src = R(3);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// STOREGLOBAL {T(4[2..])} {Upval(_ENV), 'd' Ks(3)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(3);
 TValue *src = R(4);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// RET {L1}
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
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 5, TValue);
 f->sizek = 5;
 for (int i = 0; i < 5; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "x", 1));
 }
 {
  TValue *o = &f->k[4];
  setsvalue2n(L, o, luaS_newlstr(L, "z", 1));
 }
 {
  TValue *o = &f->k[2];
  setsvalue2n(L, o, luaS_newlstr(L, "c", 1));
 }
 {
  TValue *o = &f->k[3];
  setsvalue2n(L, o, luaS_newlstr(L, "d", 1));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "y", 1));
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
