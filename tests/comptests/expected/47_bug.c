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
raviV_op_closure(L, ci, cl, 1, 0);
base = ci->u.l.base;
// MOV {T(0)} {local(x, 0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(x, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0)} {T(0..), 1 Kint(0)}
 if (stackoverflow(L,2)) { luaD_growstack(L, 2); base = ci->u.l.base; }
 L->top = R(1) + 1;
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
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0, raviX__i_3 = 0;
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
// CLOSURE {Proc%3} {T(0)}
raviV_op_closure(L, ci, cl, 1, 0);
base = ci->u.l.base;
// MOV {T(0)} {local(tryme, 0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(tryme, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0)} {T(0..), 2 Kint(0)}
 if (stackoverflow(L,2)) { luaD_growstack(L, 2); base = ci->u.l.base; }
 L->top = R(1) + 1;
{
 TValue *ra = R(1);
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
// TOINT {T(0[0..])}
{
 TValue *ra = R(1);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOVi {T(0[0..])} {Tint(0)}
{
TValue *reg = R(1);
raviX__i_0 = ivalue(reg);
}
// TOINT {T(1[0..])}
{
 TValue *ra = R(2);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOVi {T(1[0..])} {Tint(1)}
{
TValue *reg = R(2);
raviX__i_1 = ivalue(reg);
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// ADDii {Tint(0), Tint(1)} {Tint(3)}
{ raviX__i_3 = intop(+, raviX__i_0, raviX__i_1); }
// EQii {Tint(3), 11 Kint(1)} {Tbool(2)}
{ raviX__i_2 = raviX__i_3 == 11LL; }
// CALL {T(0), Tbool(2)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(2);
 setbvalue(dst_reg, raviX__i_2);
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
static int __ravifunc_3(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0;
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
// MOVi {5 Kint(0)} {Tint(0)}
raviX__i_0 = 5LL;
// MOVi {6 Kint(1)} {Tint(1)}
raviX__i_1 = 6LL;
// RET {Tint(0), Tint(1)} {L1}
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
 TValue *dst_reg = S(1);
 setivalue(dst_reg, raviX__i_1);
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
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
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
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 1, TValue);
 f->sizek = 1;
 for (int i = 0; i < 1; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "assert", 6));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 0;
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
 f->ravi_jit.jit_function = __ravifunc_3;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 0;
 f->is_vararg = 0;
 f->maxstacksize = 0;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f = parent;
}
 return cl;
}
==== 1 chunks compiled
