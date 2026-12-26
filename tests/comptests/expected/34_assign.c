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
 TValue *ra = R(0);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// STOREGLOBAL {T(0)} {Upval(_ENV), 'a' Ks(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *src = R(0);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// STOREGLOBAL {3 Kint(0)} {Upval(_ENV), 'i' Ks(1)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(1);
 TValue *src = &ival1; ival1.value_.i = 3LL;
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'a' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(0);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'i' Ks(1)} {T(1)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(1);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'i' Ks(1)} {T(3)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(1);
 TValue *dst = R(3);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// ADD {T(3), 1 Kint(1)} {T(2)}
{
 TValue *ra = R(2);
 TValue *rb = R(3);
 TValue *rc = &ival0; ival0.value_.i = 1LL;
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
// STOREGLOBAL {T(2)} {Upval(_ENV), 'i' Ks(1)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(1);
 TValue *src = R(2);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// PUT {20 Kint(2)} {T(0), T(1)}
{
 TValue *tab = R(0);
 TValue *key = R(1);
 TValue *src = &ival1; ival1.value_.i = 20LL;
 luaV_settable(L, tab, key, src);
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
 f->maxstacksize = 4;
 f->k = luaM_newvector(L, 2, TValue);
 f->sizek = 2;
 for (int i = 0; i < 2; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "a", 1));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "i", 1));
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
