==== chunk 1
typedef struct {
    int a, b;
} CodegenOpsStruct;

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
raviV_op_closure(L, ci, cl, 26, 0);
base = ci->u.l.base;
// MOV {T(0)} {local(bxor, 0)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(0);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(bxor, 0)} {T(2)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 5 Kint(0), 3 Kint(1)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setivalue(dst_reg, 3LL);
}
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, 5LL);
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 6 Kint(3)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 6LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%3} {T(0)}
raviV_op_closure(L, ci, cl, 26, 1);
base = ci->u.l.base;
// MOV {T(0)} {local(bxor_ii, 1)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(bxor_ii, 1)} {T(2)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 5 Kint(0), 3 Kint(1)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setivalue(dst_reg, 3LL);
}
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, 5LL);
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 6 Kint(3)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 6LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%4} {T(0)}
raviV_op_closure(L, ci, cl, 26, 2);
base = ci->u.l.base;
// MOV {T(0)} {local(mod, 2)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(2);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(mod, 2)} {T(2)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), -7 Kint(4), 3 Kint(1)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setivalue(dst_reg, 3LL);
}
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, -7LL);
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 2 Kint(5)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 2LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(mod, 2)} {T(2)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 5.5E0 Kflt(0), 2 Kint(5)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setivalue(dst_reg, 2LL);
}
{
 TValue *dst_reg = R(29);
 setfltvalue(dst_reg, 5.5E0 );
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 1.5E0 Kflt(1)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &fval1; fval1.value_.n = 1.5E0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%5} {T(0)}
raviV_op_closure(L, ci, cl, 26, 3);
base = ci->u.l.base;
// MOV {T(0)} {local(pow, 3)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(pow, 3)} {T(2)}
{
 const TValue *src_reg = R(3);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 2 Kint(5), 10 Kint(6)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setivalue(dst_reg, 10LL);
}
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, 2LL);
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 1.024E3 Kflt(2)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &fval1; fval1.value_.n = 1.024E3;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%6} {T(0)}
raviV_op_closure(L, ci, cl, 26, 4);
base = ci->u.l.base;
// MOV {T(0)} {local(unm, 4)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(4);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(unm, 4)} {T(2)}
{
 const TValue *src_reg = R(4);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 3 Kint(1)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, 3LL);
}
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// EQ {T(2..), -3 Kint(7)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = -3LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(unm, 4)} {T(2)}
{
 const TValue *src_reg = R(4);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 2.5E0 Kflt(3)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(29);
 setfltvalue(dst_reg, 2.5E0 );
}
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// EQ {T(2..), -2.5E0 Kflt(4)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &fval1; fval1.value_.n = -2.5E0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%7} {T(0)}
raviV_op_closure(L, ci, cl, 26, 5);
base = ci->u.l.base;
// MOV {T(0)} {local(unm_i, 5)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(5);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(unm_i, 5)} {T(2)}
{
 const TValue *src_reg = R(5);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 3 Kint(1)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, 3LL);
}
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// EQ {T(2..), -3 Kint(7)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = -3LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%8} {T(0)}
raviV_op_closure(L, ci, cl, 26, 6);
base = ci->u.l.base;
// MOV {T(0)} {local(unm_f, 6)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(unm_f, 6)} {T(2)}
{
 const TValue *src_reg = R(6);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 2.5E0 Kflt(3)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(29);
 setfltvalue(dst_reg, 2.5E0 );
}
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// EQ {T(2..), -2.5E0 Kflt(4)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &fval1; fval1.value_.n = -2.5E0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%9} {T(0)}
raviV_op_closure(L, ci, cl, 26, 7);
base = ci->u.l.base;
// MOV {T(0)} {local(sub_ff, 7)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(sub_ff, 7)} {T(2)}
{
 const TValue *src_reg = R(7);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 5.5E0 Kflt(0), 2E0 Kflt(5)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setfltvalue(dst_reg, 2E0 );
}
{
 TValue *dst_reg = R(29);
 setfltvalue(dst_reg, 5.5E0 );
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 3.5E0 Kflt(6)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &fval1; fval1.value_.n = 3.5E0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%10} {T(0)}
raviV_op_closure(L, ci, cl, 26, 8);
base = ci->u.l.base;
// MOV {T(0)} {local(div_ff, 8)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(8);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(div_ff, 8)} {T(2)}
{
 const TValue *src_reg = R(8);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 5E0 Kflt(7), 2E0 Kflt(5)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setfltvalue(dst_reg, 2E0 );
}
{
 TValue *dst_reg = R(29);
 setfltvalue(dst_reg, 5E0 );
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 2.5E0 Kflt(3)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &fval1; fval1.value_.n = 2.5E0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%11} {T(0)}
raviV_op_closure(L, ci, cl, 26, 9);
base = ci->u.l.base;
// MOV {T(0)} {local(div_ii, 9)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(9);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(div_ii, 9)} {T(2)}
{
 const TValue *src_reg = R(9);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 5 Kint(0), 2 Kint(5)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setivalue(dst_reg, 2LL);
}
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, 5LL);
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 2.5E0 Kflt(3)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &fval1; fval1.value_.n = 2.5E0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%12} {T(0)}
raviV_op_closure(L, ci, cl, 26, 10);
base = ci->u.l.base;
// MOV {T(0)} {local(compare_ff, 10)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(10);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(compare_ff, 10)} {T(0)}
{
 const TValue *src_reg = R(10);
 TValue *dst_reg = R(26);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0), 1.5E0 Kflt(1), 2.5E0 Kflt(3)} {T(0..), 3 Kint(1)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(28);
 setfltvalue(dst_reg, 2.5E0 );
}
{
 TValue *dst_reg = R(27);
 setfltvalue(dst_reg, 1.5E0 );
}
 L->top = R(26) + 3;
{
 TValue *ra = R(26);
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
// MOV {T(0[0..])} {local(eq, 23)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(23);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {T(1[0..])} {local(lt, 24)}
{
 const TValue *src_reg = R(27);
 TValue *dst_reg = R(24);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {T(2[0..])} {local(le, 25)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(25);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// EQ {local(eq, 23), false} {T(3)}
{
 int result = 0;
 TValue *rb = R(23);
 TValue *rc = &bval1; bval1.value_.b = 0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(29), result != 0);
}
// MOV {T(3)} {T(2)}
{
 const TValue *src_reg = R(29);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CBR {T(2)} {L4, L5}
{
const TValue *src_reg = R(28);
if (!l_isfalse(src_reg)) goto L4;
else goto L5;
}
L1:
 return result;
Lbounds_error:
 raviX__error_code = 13;
Lraise_error:
 raviV_raise_error(L, raviX__error_code); /* does not return */
 return result;
L2:
// EQ {local(le, 25), true} {T(2)}
{
 int result = 0;
 TValue *rb = R(25);
 TValue *rc = &bval1; bval1.value_.b = 1;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(28), result != 0);
}
// MOV {T(2)} {T(1)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(27);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L3}
goto L3;
L3:
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// MOV {local(compare_ff, 10)} {T(0)}
{
 const TValue *src_reg = R(10);
 TValue *dst_reg = R(26);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0), 2.5E0 Kflt(3), 2.5E0 Kflt(3)} {T(0..), 3 Kint(1)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(28);
 setfltvalue(dst_reg, 2.5E0 );
}
{
 TValue *dst_reg = R(27);
 setfltvalue(dst_reg, 2.5E0 );
}
 L->top = R(26) + 3;
{
 TValue *ra = R(26);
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
// MOV {T(0[0..])} {local(eq, 23)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(23);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {T(1[0..])} {local(lt, 24)}
{
 const TValue *src_reg = R(27);
 TValue *dst_reg = R(24);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {T(2[0..])} {local(le, 25)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(25);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// EQ {local(eq, 23), true} {T(3)}
{
 int result = 0;
 TValue *rb = R(23);
 TValue *rc = &bval1; bval1.value_.b = 1;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(29), result != 0);
}
// MOV {T(3)} {T(2)}
{
 const TValue *src_reg = R(29);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CBR {T(2)} {L8, L9}
{
const TValue *src_reg = R(28);
if (!l_isfalse(src_reg)) goto L8;
else goto L9;
}
L4:
// EQ {local(lt, 24), true} {T(3)}
{
 int result = 0;
 TValue *rb = R(24);
 TValue *rc = &bval1; bval1.value_.b = 1;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(29), result != 0);
}
// MOV {T(3)} {T(2)}
{
 const TValue *src_reg = R(29);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L5}
goto L5;
L5:
// MOV {T(2)} {T(1)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(27);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CBR {T(1)} {L2, L3}
{
const TValue *src_reg = R(27);
if (!l_isfalse(src_reg)) goto L2;
else goto L3;
}
L6:
// EQ {local(le, 25), true} {T(2)}
{
 int result = 0;
 TValue *rb = R(25);
 TValue *rc = &bval1; bval1.value_.b = 1;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(28), result != 0);
}
// MOV {T(2)} {T(1)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(27);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L7}
goto L7;
L7:
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%13} {T(0)}
raviV_op_closure(L, ci, cl, 26, 11);
base = ci->u.l.base;
// MOV {T(0)} {local(mov_if, 11)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(11);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'math' Ks(1)} {T(3)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(1);
 TValue *dst = R(29);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {T(3), 'type' Ks(2)} {T(3)}
{
 TValue *tab = R(29);
 TValue *key = K(2);
 TValue *dst = R(29);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(mov_if, 11)} {T(4)}
{
 const TValue *src_reg = R(11);
 TValue *dst_reg = R(30);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(4), 3 Kint(1)} {T(4..), -1 Kint(8)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(31);
 setivalue(dst_reg, 3LL);
}
 L->top = R(30) + 2;
{
 TValue *ra = R(30);
 int result = luaD_precall(L, ra, -1, 1);
 if (result) {
  if (result == 1 && -1 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// CALL {T(3), T(4..)} {T(3..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *ra = R(29);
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
// EQ {T(3..), 'float' Ks(3)} {T(2)}
{
 int result = 0;
 TValue *rb = R(29);
 TValue *rc = K(3);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(28), result != 0);
}
// MOV {T(2)} {T(1)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(27);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CBR {T(1)} {L10, L11}
{
const TValue *src_reg = R(27);
if (!l_isfalse(src_reg)) goto L10;
else goto L11;
}
L8:
// EQ {local(lt, 24), false} {T(3)}
{
 int result = 0;
 TValue *rb = R(24);
 TValue *rc = &bval1; bval1.value_.b = 0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(29), result != 0);
}
// MOV {T(3)} {T(2)}
{
 const TValue *src_reg = R(29);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L9}
goto L9;
L9:
// MOV {T(2)} {T(1)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(27);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CBR {T(1)} {L6, L7}
{
const TValue *src_reg = R(27);
if (!l_isfalse(src_reg)) goto L6;
else goto L7;
}
L10:
// MOV {local(mov_if, 11)} {T(3)}
{
 const TValue *src_reg = R(11);
 TValue *dst_reg = R(29);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(3), 3 Kint(1)} {T(3..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setivalue(dst_reg, 3LL);
}
 L->top = R(29) + 2;
{
 TValue *ra = R(29);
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
// EQ {T(3..), 3E0 Kflt(8)} {T(2)}
{
 int result = 0;
 TValue *rb = R(29);
 TValue *rc = &fval1; fval1.value_.n = 3E0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(28), result != 0);
}
// MOV {T(2)} {T(1)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(27);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L11}
goto L11;
L11:
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%14} {T(0)}
raviV_op_closure(L, ci, cl, 26, 12);
base = ci->u.l.base;
// MOV {T(0)} {local(mov_fi, 12)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(12);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'math' Ks(1)} {T(3)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(1);
 TValue *dst = R(29);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {T(3), 'type' Ks(2)} {T(3)}
{
 TValue *tab = R(29);
 TValue *key = K(2);
 TValue *dst = R(29);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(mov_fi, 12)} {T(4)}
{
 const TValue *src_reg = R(12);
 TValue *dst_reg = R(30);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(4), 3E0 Kflt(8)} {T(4..), -1 Kint(8)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(31);
 setfltvalue(dst_reg, 3E0 );
}
 L->top = R(30) + 2;
{
 TValue *ra = R(30);
 int result = luaD_precall(L, ra, -1, 1);
 if (result) {
  if (result == 1 && -1 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// CALL {T(3), T(4..)} {T(3..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *ra = R(29);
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
// EQ {T(3..), 'integer' Ks(4)} {T(2)}
{
 int result = 0;
 TValue *rb = R(29);
 TValue *rc = K(4);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(28), result != 0);
}
// MOV {T(2)} {T(1)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(27);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CBR {T(1)} {L12, L13}
{
const TValue *src_reg = R(27);
if (!l_isfalse(src_reg)) goto L12;
else goto L13;
}
L12:
// MOV {local(mov_fi, 12)} {T(3)}
{
 const TValue *src_reg = R(12);
 TValue *dst_reg = R(29);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(3), 3E0 Kflt(8)} {T(3..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setfltvalue(dst_reg, 3E0 );
}
 L->top = R(29) + 2;
{
 TValue *ra = R(29);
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
// EQ {T(3..), 3 Kint(1)} {T(2)}
{
 int result = 0;
 TValue *rb = R(29);
 TValue *rc = &ival1; ival1.value_.i = 3LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(28), result != 0);
}
// MOV {T(2)} {T(1)}
{
 const TValue *src_reg = R(28);
 TValue *dst_reg = R(27);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// BR {L13}
goto L13;
L13:
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'pcall' Ks(5)} {T(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(5);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(mov_fi, 12)} {T(3)}
{
 const TValue *src_reg = R(12);
 TValue *dst_reg = R(29);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), T(3), 3.5E0 Kflt(6)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setfltvalue(dst_reg, 3.5E0 );
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// NOT {T(2..)} {T(1)}
{
 TValue *ra = R(27);
 TValue *rb = R(28);
 int result = l_isfalse(rb);
 setbvalue(ra, result);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%15} {T(0)}
raviV_op_closure(L, ci, cl, 26, 13);
base = ci->u.l.base;
// MOV {T(0)} {local(get, 13)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(13);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(get, 13)} {T(2)}
{
 const TValue *src_reg = R(13);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// NEWTABLE {T(3)}
{
 TValue *ra = R(29);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// TPUTsk {10 Kint(6)} {T(3), 'x' Ks(6)}
{
 TValue *tab = R(29);
 TValue *key = K(6);
 TValue *src = &ival1; ival1.value_.i = 10LL;
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// CALL {T(2), T(3), 'x' Ks(6)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 TValue *src_reg = K(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 10 Kint(6)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 10LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%16} {T(0)}
raviV_op_closure(L, ci, cl, 26, 14);
base = ci->u.l.base;
// MOV {T(0)} {local(tget, 14)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(14);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(tget, 14)} {T(2)}
{
 const TValue *src_reg = R(14);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// NEWTABLE {T(3)}
{
 TValue *ra = R(29);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// TPUTsk {20 Kint(9)} {T(3), 'x' Ks(6)}
{
 TValue *tab = R(29);
 TValue *key = K(6);
 TValue *src = &ival1; ival1.value_.i = 20LL;
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// CALL {T(2), T(3), 'x' Ks(6)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 TValue *src_reg = K(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 20 Kint(9)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 20LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%17} {T(0)}
raviV_op_closure(L, ci, cl, 26, 15);
base = ci->u.l.base;
// MOV {T(0)} {local(tget_sk, 15)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(15);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(tget_sk, 15)} {T(2)}
{
 const TValue *src_reg = R(15);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// NEWTABLE {T(3)}
{
 TValue *ra = R(29);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// TPUTsk {30 Kint(10)} {T(3), 'x' Ks(6)}
{
 TValue *tab = R(29);
 TValue *key = K(6);
 TValue *src = &ival1; ival1.value_.i = 30LL;
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// CALL {T(2), T(3)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 30 Kint(10)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 30LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%18} {T(0)}
raviV_op_closure(L, ci, cl, 26, 16);
base = ci->u.l.base;
// MOV {T(0)} {local(tput, 16)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(16);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// NEWTABLE {T(0)}
{
 TValue *ra = R(26);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// MOV {T(0)} {local(t, 23)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(23);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(tput, 16)} {T(0)}
{
 const TValue *src_reg = R(16);
 TValue *dst_reg = R(26);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(t, 23)} {T(1)}
{
 const TValue *src_reg = R(23);
 TValue *dst_reg = R(27);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0), T(1), 'x' Ks(6), 40 Kint(11)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,5)) { luaD_growstack(L, 5); base = ci->u.l.base; }
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, 40LL);
}
{
 TValue *dst_reg = R(28);
 TValue *src_reg = K(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
 L->top = R(26) + 4;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {local(t, 23), 'x' Ks(6)} {T(2)}
{
 TValue *tab = R(23);
 TValue *key = K(6);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// EQ {T(2), 40 Kint(11)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 40LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%19} {T(0)}
raviV_op_closure(L, ci, cl, 26, 17);
base = ci->u.l.base;
// MOV {T(0)} {local(iaput, 17)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(17);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(iaput, 17)} {T(2)}
{
 const TValue *src_reg = R(17);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 7 Kint(12)} {T(2), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, 7LL);
}
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// GETik {T(2), 1 Kint(2)} {T(2)}
{
 TValue *tab = R(28);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *dst = R(28);
 luaV_gettable(L, tab, key, dst);
 base = ci->u.l.base;
}
// EQ {T(2), 7 Kint(12)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 7LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'pcall' Ks(5)} {T(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(5);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(iaput, 17)} {T(3)}
{
 const TValue *src_reg = R(17);
 TValue *dst_reg = R(29);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), T(3), 'x' Ks(6)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 TValue *src_reg = K(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// NOT {T(2..)} {T(1)}
{
 TValue *ra = R(27);
 TValue *rb = R(28);
 int result = l_isfalse(rb);
 setbvalue(ra, result);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%20} {T(0)}
raviV_op_closure(L, ci, cl, 26, 18);
base = ci->u.l.base;
// MOV {T(0)} {local(faput, 18)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(18);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(faput, 18)} {T(2)}
{
 const TValue *src_reg = R(18);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 7.5E0 Kflt(9)} {T(2), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(29);
 setfltvalue(dst_reg, 7.5E0 );
}
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// GETik {T(2), 1 Kint(2)} {T(2)}
{
 TValue *tab = R(28);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *dst = R(28);
 luaV_gettable(L, tab, key, dst);
 base = ci->u.l.base;
}
// EQ {T(2), 7.5E0 Kflt(9)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &fval1; fval1.value_.n = 7.5E0;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'pcall' Ks(5)} {T(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(5);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(faput, 18)} {T(3)}
{
 const TValue *src_reg = R(18);
 TValue *dst_reg = R(29);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), T(3), 'x' Ks(6)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 TValue *src_reg = K(6);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// NOT {T(2..)} {T(1)}
{
 TValue *ra = R(27);
 TValue *rb = R(28);
 int result = l_isfalse(rb);
 setbvalue(ra, result);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%21} {T(0)}
raviV_op_closure(L, ci, cl, 26, 19);
base = ci->u.l.base;
// MOV {T(0)} {local(to_closure, 19)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(19);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(to_closure, 19)} {T(2)}
{
 const TValue *src_reg = R(19);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CLOSURE {Proc%22} {T(3)}
raviV_op_closure(L, ci, cl, 29, 20);
base = ci->u.l.base;
// CALL {T(2), T(3)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 8 Kint(13)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 8LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'pcall' Ks(5)} {T(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(5);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(to_closure, 19)} {T(3)}
{
 const TValue *src_reg = R(19);
 TValue *dst_reg = R(29);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), T(3), 8 Kint(13)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 setivalue(dst_reg, 8LL);
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// NOT {T(2..)} {T(1)}
{
 TValue *ra = R(27);
 TValue *rb = R(28);
 int result = l_isfalse(rb);
 setbvalue(ra, result);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%23} {T(0)}
raviV_op_closure(L, ci, cl, 26, 21);
base = ci->u.l.base;
// MOV {T(0)} {local(to_string, 20)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(20);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(to_string, 20)} {T(2)}
{
 const TValue *src_reg = R(20);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 'abc' Ks(7)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(29);
 TValue *src_reg = K(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 'abc' Ks(7)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = K(7);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'pcall' Ks(5)} {T(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(5);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(to_string, 20)} {T(3)}
{
 const TValue *src_reg = R(20);
 TValue *dst_reg = R(29);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// NEWTABLE {T(4)}
{
 TValue *ra = R(30);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// CALL {T(2), T(3), T(4)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// NOT {T(2..)} {T(1)}
{
 TValue *ra = R(27);
 TValue *rb = R(28);
 int result = l_isfalse(rb);
 setbvalue(ra, result);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'debug' Ks(8)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(8);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {T(0), 'getregistry' Ks(9)} {T(0)}
{
 TValue *tab = R(26);
 TValue *key = K(9);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// CALL {T(0)} {T(0), 1 Kint(2)}
 if (stackoverflow(L,2)) { luaD_growstack(L, 2); base = ci->u.l.base; }
 L->top = R(26) + 1;
{
 TValue *ra = R(26);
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
// NEWTABLE {T(1)}
{
 TValue *ra = R(27);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// TPUTsk {'CodegenOpsType' Ks(10)} {T(1), '__name' Ks(11)}
{
 TValue *tab = R(27);
 TValue *key = K(11);
 TValue *src = K(10);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// PUTsk {T(1)} {T(0), 'CodegenOpsType' Ks(10)}
{
 TValue *tab = R(26);
 TValue *key = K(10);
 TValue *src = R(27);
 raviV_settable_sskey(L, tab, key, src);
 base = ci->u.l.base;
}
// CLOSURE {Proc%24} {T(0)}
raviV_op_closure(L, ci, cl, 26, 22);
base = ci->u.l.base;
// MOV {T(0)} {local(to_type, 21)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(21);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'setmetatable' Ks(12)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(12);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// NEWTABLE {T(1)}
{
 TValue *ra = R(27);
 raviV_op_newtable(L, ci, ra, 0, 0);
base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'debug' Ks(8)} {T(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(8);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// GETsk {T(2), 'getregistry' Ks(9)} {T(2)}
{
 TValue *tab = R(28);
 TValue *key = K(9);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// CALL {T(2)} {T(2), 1 Kint(2)}
 if (stackoverflow(L,2)) { luaD_growstack(L, 2); base = ci->u.l.base; }
 L->top = R(28) + 1;
{
 TValue *ra = R(28);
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
// GETsk {T(2), 'CodegenOpsType' Ks(10)} {T(2)}
{
 TValue *tab = R(28);
 TValue *key = K(10);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// CALL {T(0), T(1), T(2)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
 L->top = R(26) + 3;
{
 TValue *ra = R(26);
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
// MOV {T(0[0..])} {local(v, 23)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(23);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(to_type, 21)} {T(2)}
{
 const TValue *src_reg = R(21);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(v, 23)} {T(3)}
{
 const TValue *src_reg = R(23);
 TValue *dst_reg = R(29);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), T(3)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// EQ {T(2..), local(v, 23)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = R(23);
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// LOADGLOBAL {Upval(_ENV), 'pcall' Ks(5)} {T(2)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(5);
 TValue *dst = R(28);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(to_type, 21)} {T(3)}
{
 const TValue *src_reg = R(21);
 TValue *dst_reg = R(29);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), T(3), 'abc' Ks(7)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,4)) { luaD_growstack(L, 4); base = ci->u.l.base; }
{
 TValue *dst_reg = R(30);
 TValue *src_reg = K(7);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
 L->top = R(28) + 3;
{
 TValue *ra = R(28);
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
// NOT {T(2..)} {T(1)}
{
 TValue *ra = R(27);
 TValue *rb = R(28);
 int result = l_isfalse(rb);
 setbvalue(ra, result);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// CLOSURE {Proc%25} {T(0)}
raviV_op_closure(L, ci, cl, 26, 23);
base = ci->u.l.base;
// MOV {T(0)} {local(embedded_C, 22)}
{
 const TValue *src_reg = R(26);
 TValue *dst_reg = R(22);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// LOADGLOBAL {Upval(_ENV), 'assert' Ks(0)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(0);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// MOV {local(embedded_C, 22)} {T(2)}
{
 const TValue *src_reg = R(22);
 TValue *dst_reg = R(28);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(2), 41 Kint(14)} {T(2..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(29);
 setivalue(dst_reg, 41LL);
}
 L->top = R(28) + 2;
{
 TValue *ra = R(28);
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
// EQ {T(2..), 42 Kint(15)} {T(1)}
{
 int result = 0;
 TValue *rb = R(28);
 TValue *rc = &ival1; ival1.value_.i = 42LL;
 if (ttisinteger(rb) && ttisinteger(rc))
  result = (ivalue(rb) == ivalue(rc));
 else {
  result = luaV_equalobj(L, rb, rc);
  base = ci->u.l.base;
 }
 setbvalue(R(27), result != 0);
}
// CALL {T(0), T(1)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// LOADGLOBAL {Upval(_ENV), 'print' Ks(13)} {T(0)}
{
 TValue *tab = cl->upvals[0]->v;
 TValue *key = K(13);
 TValue *dst = R(26);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
}
// CALL {T(0), 'codegen_ops Ok' Ks(14)} {T(0..), 1 Kint(2)}
 if (stackoverflow(L,3)) { luaD_growstack(L, 3); base = ci->u.l.base; }
{
 TValue *dst_reg = R(27);
 TValue *src_reg = K(14);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.gc = src_reg->value_.gc;
}
 L->top = R(26) + 2;
{
 TValue *ra = R(26);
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
// BXOR {local(a, 0), local(b, 1)} {T(0)}
{
 TValue *ra = R(2);
 TValue *rb = R(0);
 TValue *rc = R(1);
 luaO_arith(L, 9, rb, rc, ra);
base = ci->u.l.base;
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
 const TValue *src_reg = R(2);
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
static int __ravifunc_3(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0;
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
// TOINT {local(a, 0)}
{
 TValue *ra = R(0);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// TOINT {local(b, 1)}
{
 TValue *ra = R(1);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// BXORii {local(a, 0), local(b, 1)} {Tint(0)}
{ raviX__i_0 = ivalue(R(0)) ^ ivalue(R(1)); }
// RET {Tint(0)} {L1}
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
 setivalue(dst_reg, raviX__i_0);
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
static int __ravifunc_4(lua_State *L) {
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
// MOD {local(a, 0), local(b, 1)} {T(0)}
{
 TValue *ra = R(2);
 TValue *rb = R(0);
 TValue *rc = R(1);
 luaO_arith(L, 3, rb, rc, ra);
base = ci->u.l.base;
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
 const TValue *src_reg = R(2);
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
static int __ravifunc_5(lua_State *L) {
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
// POW {local(a, 0), local(b, 1)} {T(0)}
{
 TValue *ra = R(2);
 TValue *rb = R(0);
 TValue *rc = R(1);
 luaO_arith(L, 4, rb, rc, ra);
base = ci->u.l.base;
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
 const TValue *src_reg = R(2);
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
static int __ravifunc_6(lua_State *L) {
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
// UNM {local(a, 0)} {T(0)}
{
 lua_Number n = 0.0;
 TValue *rb = R(0);
 TValue *ra = R(1);
 if (ttisinteger(rb)) {
  lua_Integer i = ivalue(rb);
  setivalue(ra, intop(-, 0, i));
 } else if (tonumberns(rb, n)) {
  setfltvalue(ra, luai_numunm(L, n));
 } else {
  luaT_trybinTM(L, rb, rb, ra, TM_UNM);
base = ci->u.l.base;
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
static int __ravifunc_7(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0;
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
// TOINT {local(a, 0)}
{
 TValue *ra = R(0);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// UNMi {local(a, 0)} {Tint(0)}
{
 TValue *rb = R(0);
 raviX__i_0 = -ivalue(rb);
}
// RET {Tint(0)} {L1}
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
 setivalue(dst_reg, raviX__i_0);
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
static int __ravifunc_8(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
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
// TOFLT {local(a, 0)}
{
 TValue *ra = R(0);
 lua_Number n = 0;
 if (ttisnumber(ra)) { n = (ttisinteger(ra) ? (double) ivalue(ra) : fltvalue(ra)); setfltvalue(ra, n); }
 else {
  raviX__error_code = 1;
  goto Lraise_error;
 }
}
// UNMf {local(a, 0)} {Tflt(0)}
{
 TValue *rb = R(0);
 raviX__f_0 = -fltvalue(rb);
}
// RET {Tflt(0)} {L1}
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
 setfltvalue(dst_reg, raviX__f_0);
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
static int __ravifunc_9(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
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
// TOFLT {local(a, 0)}
{
 TValue *ra = R(0);
 lua_Number n = 0;
 if (ttisnumber(ra)) { n = (ttisinteger(ra) ? (double) ivalue(ra) : fltvalue(ra)); setfltvalue(ra, n); }
 else {
  raviX__error_code = 1;
  goto Lraise_error;
 }
}
// TOFLT {local(b, 1)}
{
 TValue *ra = R(1);
 lua_Number n = 0;
 if (ttisnumber(ra)) { n = (ttisinteger(ra) ? (double) ivalue(ra) : fltvalue(ra)); setfltvalue(ra, n); }
 else {
  raviX__error_code = 1;
  goto Lraise_error;
 }
}
// SUBff {local(a, 0), local(b, 1)} {Tflt(0)}
{ raviX__f_0 = fltvalue(R(0)) - fltvalue(R(1)); }
// RET {Tflt(0)} {L1}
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
 setfltvalue(dst_reg, raviX__f_0);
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
static int __ravifunc_10(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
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
// TOFLT {local(a, 0)}
{
 TValue *ra = R(0);
 lua_Number n = 0;
 if (ttisnumber(ra)) { n = (ttisinteger(ra) ? (double) ivalue(ra) : fltvalue(ra)); setfltvalue(ra, n); }
 else {
  raviX__error_code = 1;
  goto Lraise_error;
 }
}
// TOFLT {local(b, 1)}
{
 TValue *ra = R(1);
 lua_Number n = 0;
 if (ttisnumber(ra)) { n = (ttisinteger(ra) ? (double) ivalue(ra) : fltvalue(ra)); setfltvalue(ra, n); }
 else {
  raviX__error_code = 1;
  goto Lraise_error;
 }
}
// DIVff {local(a, 0), local(b, 1)} {Tflt(0)}
{ raviX__f_0 = fltvalue(R(0)) / fltvalue(R(1)); }
// RET {Tflt(0)} {L1}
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
 setfltvalue(dst_reg, raviX__f_0);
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
static int __ravifunc_11(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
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
// TOINT {local(a, 0)}
{
 TValue *ra = R(0);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// TOINT {local(b, 1)}
{
 TValue *ra = R(1);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// DIVii {local(a, 0), local(b, 1)} {Tflt(0)}
{ raviX__f_0 = ((lua_Number)(ivalue(R(0)))) / ((lua_Number)(ivalue(R(1)))); }
// RET {Tflt(0)} {L1}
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
 setfltvalue(dst_reg, raviX__f_0);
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
static int __ravifunc_12(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0, raviX__i_1 = 0, raviX__i_2 = 0;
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
// TOFLT {local(a, 0)}
{
 TValue *ra = R(0);
 lua_Number n = 0;
 if (ttisnumber(ra)) { n = (ttisinteger(ra) ? (double) ivalue(ra) : fltvalue(ra)); setfltvalue(ra, n); }
 else {
  raviX__error_code = 1;
  goto Lraise_error;
 }
}
// TOFLT {local(b, 1)}
{
 TValue *ra = R(1);
 lua_Number n = 0;
 if (ttisnumber(ra)) { n = (ttisinteger(ra) ? (double) ivalue(ra) : fltvalue(ra)); setfltvalue(ra, n); }
 else {
  raviX__error_code = 1;
  goto Lraise_error;
 }
}
// EQff {local(a, 0), local(b, 1)} {Tbool(0)}
{ raviX__i_0 = fltvalue(R(0)) == fltvalue(R(1)); }
// LTff {local(a, 0), local(b, 1)} {Tbool(1)}
{ raviX__i_1 = fltvalue(R(0)) < fltvalue(R(1)); }
// LEff {local(a, 0), local(b, 1)} {Tbool(2)}
{ raviX__i_2 = fltvalue(R(0)) <= fltvalue(R(1)); }
// RET {Tbool(0), Tbool(1), Tbool(2)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 3;
 if (wanted == -1) wanted = available;
 int j = 0;
 if (0 < available) {
{
 TValue *dst_reg = S(0);
 setbvalue(dst_reg, raviX__i_0);
}
 }
 j++;
 if (1 < available) {
{
 TValue *dst_reg = S(1);
 setbvalue(dst_reg, raviX__i_1);
}
 }
 j++;
 if (2 < available) {
{
 TValue *dst_reg = S(2);
 setbvalue(dst_reg, raviX__i_2);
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
static int __ravifunc_13(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0;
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
// TOINT {local(a, 0)}
{
 TValue *ra = R(0);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// MOV {local(a, 0)} {Tint(0)}
{
TValue *reg = R(0);
raviX__i_0 = ivalue(reg);
}
// MOVif {Tint(0)} {Tflt(0)}
{
 TValue *rb = &ival0; ival0.value_.i = raviX__i_0;
 lua_Number n = 0.0;
 if (!tonumberns(rb, n)) {
  raviX__error_code = 1;
  goto Lraise_error;
 }
 raviX__f_0 = n;
}
// RET {Tflt(0)} {L1}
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
 setfltvalue(dst_reg, raviX__f_0);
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
static int __ravifunc_14(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0;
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
// TOFLT {local(a, 0)}
{
 TValue *ra = R(0);
 lua_Number n = 0;
 if (ttisnumber(ra)) { n = (ttisinteger(ra) ? (double) ivalue(ra) : fltvalue(ra)); setfltvalue(ra, n); }
 else {
  raviX__error_code = 1;
  goto Lraise_error;
 }
}
// MOV {local(a, 0)} {Tflt(0)}
{
TValue *reg = R(0);
raviX__f_0 = fltvalue(reg);
}
// MOVfi {Tflt(0)} {Tint(0)}
{
 TValue *rb = &fval0; fval0.value_.n = raviX__f_0;
 lua_Integer i = 0;
 if (!tointegerns(rb, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 raviX__i_0 = i;
}
// RET {Tint(0)} {L1}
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
 setivalue(dst_reg, raviX__i_0);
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
static int __ravifunc_15(lua_State *L) {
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
// GET {local(t, 0), local(k, 1)} {T(0)}
{
 TValue *tab = R(0);
 TValue *key = R(1);
 TValue *dst = R(2);
 luaV_gettable(L, tab, key, dst);
 base = ci->u.l.base;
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
 const TValue *src_reg = R(2);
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
static int __ravifunc_16(lua_State *L) {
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
// TOTABLE {local(t, 0)}
{
 TValue *ra = R(0);
 if (!ttisLtable(ra)) {
  raviX__error_code = 4;
  goto Lraise_error;
 }
}
// TGET {local(t, 0), local(k, 1)} {T(0)}
{
 TValue *tab = R(0);
 TValue *key = R(1);
 TValue *dst = R(2);
 luaV_gettable(L, tab, key, dst);
 base = ci->u.l.base;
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
 const TValue *src_reg = R(2);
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
static int __ravifunc_17(lua_State *L) {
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
// TOTABLE {local(t, 0)}
{
 TValue *ra = R(0);
 if (!ttisLtable(ra)) {
  raviX__error_code = 4;
  goto Lraise_error;
 }
}
// TGETsk {local(t, 0), 'x' Ks(0)} {T(0)}
{
 TValue *tab = R(0);
 TValue *key = K(0);
 TValue *dst = R(1);
 raviV_gettable_sskey(L, tab, key, dst);
 base = ci->u.l.base;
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
static int __ravifunc_18(lua_State *L) {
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
// TOTABLE {local(t, 0)}
{
 TValue *ra = R(0);
 if (!ttisLtable(ra)) {
  raviX__error_code = 4;
  goto Lraise_error;
 }
}
// MOV {local(v, 2)} {T(0)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(3);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// TPUT {T(0)} {local(t, 0), local(k, 1)}
{
 TValue *tab = R(0);
 TValue *key = R(1);
 TValue *src = R(3);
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
static int __ravifunc_19(lua_State *L) {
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
// NEWIARRAY {T(0)}
{
 TValue *ra = R(2);
 raviV_op_newarrayint(L, ci, ra);
base = ci->u.l.base;
}
// MOV {T(0)} {local(a, 1)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(v, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(2);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// IAPUT {T(0)} {local(a, 1), 1 Kint(0)}
{
 TValue *tab = R(1);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *src = R(2);
 luaV_settable(L, tab, key, src);
 base = ci->u.l.base;
}
// MOV {local(a, 1)} {T(0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(2);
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
 const TValue *src_reg = R(2);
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
static int __ravifunc_20(lua_State *L) {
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
// NEWFARRAY {T(0)}
{
 TValue *ra = R(2);
 raviV_op_newarrayfloat(L, ci, ra);
base = ci->u.l.base;
}
// MOV {T(0)} {local(a, 1)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// MOV {local(v, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(2);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// FAPUT {T(0)} {local(a, 1), 1 Kint(0)}
{
 TValue *tab = R(1);
 TValue *key = &ival0; ival0.value_.i = 1LL;
 TValue *src = R(2);
 luaV_settable(L, tab, key, src);
 base = ci->u.l.base;
}
// MOV {local(a, 1)} {T(0)}
{
 const TValue *src_reg = R(1);
 TValue *dst_reg = R(2);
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
 const TValue *src_reg = R(2);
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
static int __ravifunc_21(lua_State *L) {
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
// TOCLOSURE {local(f, 0)}
{
 TValue *ra = R(0);
 if (!ttisnil(ra) && !ttisclosure(ra)) {
  raviX__error_code = 15;
  goto Lraise_error;
 }
}
// MOV {local(f, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// CALL {T(0)} {T(0..), -1 Kint(0)}
 if (stackoverflow(L,2)) { luaD_growstack(L, 2); base = ci->u.l.base; }
 L->top = R(1) + 1;
{
 TValue *ra = R(1);
 int result = luaD_precall(L, ra, -1, 1);
 if (result) {
  if (result == 1 && -1 >= 0)
   L->top = ci->top;
 }
 else {  /* Lua function */
  result = luaV_execute(L);
  if (result) L->top = ci->top;
 }
 base = ci->u.l.base;
}
// RET {T(0..)} {L1}
{
 TValue *stackbase = ci->func;
 int wanted = ci->nresults;
 result = wanted == -1 ? 0 : 1;
 int available = 0;
 {
  TValue *start_vararg = R(1) ;
  available = (L->top - start_vararg) + 0;
 }
 if (wanted == -1) wanted = available;
 int j = 0;
 {
 int reg = 1;
  while (j < available) {
   TValue *dest_reg = S(j);
   TValue *src_reg = R(reg);
   dest_reg->tt_ = src_reg->tt_; dest_reg->value_.gc = src_reg->value_.gc;
   j++, reg++;
  }
 }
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
static int __ravifunc_22(lua_State *L) {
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
// RET {8 Kint(0)} {L1}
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
 setivalue(dst_reg, 8LL);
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
static int __ravifunc_23(lua_State *L) {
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
// TOSTRING {local(s, 0)}
{
 TValue *ra = R(0);
 if (!ttisnil(ra) && !ttisstring(ra)) {
  raviX__error_code = 14;
  goto Lraise_error;
 }
}
// MOV {local(s, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(1);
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
static int __ravifunc_24(lua_State *L) {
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
// TOTYPE {'CodegenOpsType' Ks(0)} {local(v, 0)}
{
 TValue *ra = R(0);
 if (!ttisnil(ra)) {
  TValue *rb = K(0);
  if (!ttisshrstring(rb) || !raviV_check_usertype(L, tsvalue(rb), ra)) {
   raviX__error_code = 16;
   goto Lraise_error;
  }
 }
}
// MOV {local(v, 0)} {T(0)}
{
 const TValue *src_reg = R(0);
 TValue *dst_reg = R(1);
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
static int __ravifunc_25(lua_State *L) {
int raviX__error_code = 0;
int result = 0;
CallInfo *ci = L->ci;
LClosure *cl = clLvalue(ci->func);
TValue *k = cl->p->k;
StkId base = ci->u.l.base;
lua_Integer raviX__i_0 = 0;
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
// TOINT {local(i, 0)}
{
 TValue *ra = R(0);
 lua_Integer i = 0;
 if (!tointegerns(ra, &i)) {
  raviX__error_code = 0;
  goto Lraise_error;
 }
 setivalue(ra, i);
}
// INIT {Tint(0)}
raviX__i_0 = 0LL;
// C__NEW {'CodegenOpsStruct' Ks(0), 1 Kint(0)} {T(0)}
{
  TValue *raviX__elements = &ival0; ival0.value_.i = 1LL;
  TValue *raviX__target = R(2);
  if (ttisinteger(raviX__elements)) {
   lua_Integer n = ivalue(raviX__elements);
   size_t raviX__size = sizeof(CodegenOpsStruct)* n;
   Udata *u = luaS_newudata(L, raviX__size);
   setuvalue(L, raviX__target, u);
  }
  else {
   raviX__error_code = 16;
   goto Lraise_error;
  }
}
// MOV {T(0)} {local(u, 1)}
{
 const TValue *src_reg = R(2);
 TValue *dst_reg = R(1);
 dst_reg->tt_ = src_reg->tt_;
 dst_reg->value_.n = src_reg->value_.n;
}
// C__UNSAFE {local(i, 0), Tint(0), local(u, 1)} { C code }
{
 lua_Integer i = ivalue(R(0));
 lua_Integer j = raviX__i_0;
 Ravi_StringOrUserData u = {0};
 {
  TValue *raviX__u = R(1);
  if (ttisfulluserdata(raviX__u)) {
   u.ptr = getudatamem(uvalue(raviX__u));
   u.len = (unsigned int) sizeudata(gco2u(raviX__u));
  }
  else if (ttislightuserdata(raviX__u)) {
   u.ptr = pvalue(raviX__u);
   u.len = 0;
  }
  else if (ttisstring(raviX__u)) {
   u.ptr = svalue(raviX__u);
   u.len = vslen(raviX__u);
  }
  else {
   raviX__error_code = 16;
   goto Lraise_error;
  }
 }
 {
        CodegenOpsStruct *s = (CodegenOpsStruct *) u.ptr;
        s->b = i + 1;
        j = s->b;
    
 }
 {
   TValue *raviX__var = R(0);
setivalue(raviX__var, i);
 }
 {
  raviX__i_0 = j;
 }

}
// RET {Tint(0)} {L1}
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
 setivalue(dst_reg, raviX__i_0);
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
 f->maxstacksize = 31;
 f->k = luaM_newvector(L, 15, TValue);
 f->sizek = 15;
 for (int i = 0; i < 15; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[3];
  setsvalue2n(L, o, luaS_newlstr(L, "float", 5));
 }
 {
  TValue *o = &f->k[6];
  setsvalue2n(L, o, luaS_newlstr(L, "x", 1));
 }
 {
  TValue *o = &f->k[14];
  setsvalue2n(L, o, luaS_newlstr(L, "codegen_ops Ok", 14));
 }
 {
  TValue *o = &f->k[11];
  setsvalue2n(L, o, luaS_newlstr(L, "__name", 6));
 }
 {
  TValue *o = &f->k[7];
  setsvalue2n(L, o, luaS_newlstr(L, "abc", 3));
 }
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "assert", 6));
 }
 {
  TValue *o = &f->k[12];
  setsvalue2n(L, o, luaS_newlstr(L, "setmetatable", 12));
 }
 {
  TValue *o = &f->k[2];
  setsvalue2n(L, o, luaS_newlstr(L, "type", 4));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "math", 4));
 }
 {
  TValue *o = &f->k[8];
  setsvalue2n(L, o, luaS_newlstr(L, "debug", 5));
 }
 {
  TValue *o = &f->k[10];
  setsvalue2n(L, o, luaS_newlstr(L, "CodegenOpsType", 14));
 }
 {
  TValue *o = &f->k[5];
  setsvalue2n(L, o, luaS_newlstr(L, "pcall", 5));
 }
 {
  TValue *o = &f->k[13];
  setsvalue2n(L, o, luaS_newlstr(L, "print", 5));
 }
 {
  TValue *o = &f->k[9];
  setsvalue2n(L, o, luaS_newlstr(L, "getregistry", 11));
 }
 {
  TValue *o = &f->k[4];
  setsvalue2n(L, o, luaS_newlstr(L, "integer", 7));
 }
 f->upvalues = luaM_newvector(L, 1, Upvaldesc);
 f->sizeupvalues = 1;
 f->upvalues[0].instack = 1;
 f->upvalues[0].idx = 0;
 f->upvalues[0].name = NULL; // _ENV
 f->upvalues[0].usertype = NULL;
 f->upvalues[0].ravi_type = 128;
 f->p = luaM_newvector(L, 24, Proto *);
 f->sizep = 24;
 for (int i = 0; i < 24; i++)
   f->p[i] = NULL;
 f->p[0] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[0];
 f->ravi_jit.jit_function = __ravifunc_2;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[1] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[1];
 f->ravi_jit.jit_function = __ravifunc_3;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[2] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[2];
 f->ravi_jit.jit_function = __ravifunc_4;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[3] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[3];
 f->ravi_jit.jit_function = __ravifunc_5;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[4] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[4];
 f->ravi_jit.jit_function = __ravifunc_6;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[5] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[5];
 f->ravi_jit.jit_function = __ravifunc_7;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 1;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[6] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[6];
 f->ravi_jit.jit_function = __ravifunc_8;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 1;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[7] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[7];
 f->ravi_jit.jit_function = __ravifunc_9;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[8] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[8];
 f->ravi_jit.jit_function = __ravifunc_10;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[9] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[9];
 f->ravi_jit.jit_function = __ravifunc_11;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[10] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[10];
 f->ravi_jit.jit_function = __ravifunc_12;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[11] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[11];
 f->ravi_jit.jit_function = __ravifunc_13;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 1;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[12] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[12];
 f->ravi_jit.jit_function = __ravifunc_14;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 1;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[13] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[13];
 f->ravi_jit.jit_function = __ravifunc_15;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[14] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[14];
 f->ravi_jit.jit_function = __ravifunc_16;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 2;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[15] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[15];
 f->ravi_jit.jit_function = __ravifunc_17;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 1, TValue);
 f->sizek = 1;
 for (int i = 0; i < 1; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "x", 1));
 }
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[16] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[16];
 f->ravi_jit.jit_function = __ravifunc_18;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 3;
 f->is_vararg = 0;
 f->maxstacksize = 4;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[17] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[17];
 f->ravi_jit.jit_function = __ravifunc_19;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[18] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[18];
 f->ravi_jit.jit_function = __ravifunc_20;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[19] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[19];
 f->ravi_jit.jit_function = __ravifunc_21;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[20] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[20];
 f->ravi_jit.jit_function = __ravifunc_22;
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
 f->p[21] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[21];
 f->ravi_jit.jit_function = __ravifunc_23;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 0, TValue);
 f->sizek = 0;
 for (int i = 0; i < 0; i++)
  setnilvalue(&f->k[i]);
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[22] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[22];
 f->ravi_jit.jit_function = __ravifunc_24;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 2;
 f->k = luaM_newvector(L, 1, TValue);
 f->sizek = 1;
 for (int i = 0; i < 1; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "CodegenOpsType", 14));
 }
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 f->p[23] = luaF_newproto(L);
{ 
 Proto *parent = f; f = f->p[23];
 f->ravi_jit.jit_function = __ravifunc_25;
 f->ravi_jit.jit_status = RAVI_JIT_COMPILED;
 f->numparams = 1;
 f->is_vararg = 0;
 f->maxstacksize = 3;
 f->k = luaM_newvector(L, 2, TValue);
 f->sizek = 2;
 for (int i = 0; i < 2; i++)
  setnilvalue(&f->k[i]);
 {
  TValue *o = &f->k[0];
  setsvalue2n(L, o, luaS_newlstr(L, "CodegenOpsStruct", 16));
 }
 {
  TValue *o = &f->k[1];
  setsvalue2n(L, o, luaS_newlstr(L, "        CodegenOpsStruct *s = (CodegenOpsStruct *) u.ptr;\n        s->b = i + 1;\n        j = s->b;\n    ", 102));
 }
 f->upvalues = luaM_newvector(L, 0, Upvaldesc);
 f->sizeupvalues = 0;
 f = parent;
}
 return cl;
}
==== 1 chunks compiled
