==== chunk 1
static int __ravifunc_1(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Number raviX__f_0 = 0, raviX__f_1 = 0, raviX__f_2 = 0, raviX__f_3 = 0;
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
// MOVf {1E0 Kflt(0)} {Tflt(0)}
raviX__f_0 = 1E0;
// CONCAT {Tflt(0), ' test ' Ks(0), Tflt(0)} {T(0)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
{
 TValue *dst_reg = R(3);
 setfltvalue(dst_reg, raviX__f_0);
}
{
 TValue *dst_reg = R(4);
 TValue *src_reg = K(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
{
 TValue *dst_reg = R(5);
 setfltvalue(dst_reg, raviX__f_0);
}
 L->top = R(3) + 3;
 luaV_concat(L, 3);
 base = ci->u.l.base;
 L->top = ci->top;
{
 const TValue *src_reg = R(3);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
}
// MOV {T(0)} {local(y, 0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOVf {2E0 Kflt(1)} {Tflt(1)}
raviX__f_1 = 2E0;
// ADDfi {Tflt(0), 1 Kint(0)} {Tflt(2)}
{ raviX__f_2 = raviX__f_0 + ((lua_Number)(1LL)); }
// MOV {local(y, 0)} {T(1)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(2);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// ADDfi {Tflt(1), 2 Kint(1)} {Tflt(3)}
{ raviX__f_3 = raviX__f_1 + ((lua_Number)(2LL)); }
// CONCAT {Tflt(2), ' ' Ks(1), T(1), ' ' Ks(1), Tflt(3)} {T(0)}
 if (stackoverflow(L,5)) { luaD_growstack(L, 5); base = ci->u.l.base; }
{
{
 TValue *dst_reg = R(3);
 setfltvalue(dst_reg, raviX__f_2);
}
{
 TValue *dst_reg = R(4);
 TValue *src_reg = K(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(5);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
{
 TValue *dst_reg = R(6);
 TValue *src_reg = K(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
{
 TValue *dst_reg = R(7);
 setfltvalue(dst_reg, raviX__f_3);
}
 L->top = R(3) + 5;
 luaV_concat(L, 5);
 base = ci->u.l.base;
 L->top = ci->top;
{
 const TValue *src_reg = R(3);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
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
 f->k = luaM_newvector(L, 2, TValue);
 f->sizek = 2;
 for (int i = 0; i < 2; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, " ", 1));
 }
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, " test ", 6));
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
