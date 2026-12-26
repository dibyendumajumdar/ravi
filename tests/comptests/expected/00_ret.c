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
// RET {1 Kint(0), 'hello' Ks(0), 5.6E0 Kflt(0), true} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 4;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 TValue *dst_reg = S(0);
 setivalue(dst_reg, 1LL);
}
 }
 j++;
 if (1 < available) {
{
 TValue *dst_reg = S(1);
 TValue *src_reg = K(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
 }
 j++;
 if (2 < available) {
{
 TValue *dst_reg = S(2);
 setfltvalue(dst_reg, 5.6E0 );
}
 }
 j++;
 if (3 < available) {
{
 TValue *dst_reg = S(3);
 setbvalue(dst_reg, 1);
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
 f->maxstacksize = 0;
 f->k = luaM_newvector(L, 1, TValue);
 f->sizek = 1;
 for (int i = 0; i < 1; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "hello", 5));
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
