```
Program           -> SeperateStatement*
SeperateStatement -> Statement EndStatement
EndStatement      -> V_NEWLINE
                   | V_EOF

OptionalBlock     -> : Statement* ::
                   | , Statement
OParen<T>         -> ( T )
                   | T

Statement         -> LetState
                   | InitState
                   | IfState
                   | ForState
                   | ForeachState
                   | WhileState
                   | DefineState
                   | CallState
                   | ReturnState
                   | IncDecState
                   | V_BREAK
                   | V_SKIP

LetState          -> V_LET NewID (= Expr | ε)
InitState         -> ValID = Expr

OptionalIfBlock   -> , Statement ElseIfTail
                   | : Statement* (ElseIfTail | ::)

IfState           -> if OParen<Expr> OptionalIfBlock
ElseIfTail        -> else if OParen<Expr> OptionalIfBlock
                   | ElseTail
ElseTail          -> else OptionalBlock
                   | ε

ForState          -> for OParen<ForHeader> OptionalBlock
ForHeader         -> ForHeaderInit; Expr; ForHeaderEnd
                   | ForHeaderInit to Expr
ForHeaderInit     -> LetState
                   | InitState
                   | Expr
ForHeaderEnd      -> IncDecState
                   | InitState

ForeachState      -> foreach OParen<let NewID in ValID> OptionalBlock

WhileState        -> while OParen<Expr> OptionalBlock

DefineState       -> define NewID(Params) OptionalBlock
Params            -> NewID ParamsList
                   | ε
ParamsList        -> , NewID ParamsList
                   | ε

CallState         -> call CallExpr

ReturnState       -> return Expr

IncDecState       -> inc ValID IncDecTail
                   | dec ValID IncDecTail
IncDecTail        -> by Expr
                   | ε

Expr              -> AndExpr ExprTail
ExprTail          -> OrValue Expr
                   | ε
AndExpr           -> CompExpr AndExprTail
AndExprTail       -> AndValue AndExpr
                   | ε
CompExpr          -> AddExpr CompExprTail
CompExprTail      -> CompValue AddExpr
                   | ε
AddExpr           -> MultExpr AddExprTail
AddExprTail       -> AddValue AddExpr
                   | ε
MultExpr          -> FinalValue MultExprTail
MultExprTail      -> MultValue MultExpr
                   | ε
FinalValue        -> (Expr)
                   | - Expr
                   | !Expr
                   | literal
                   | CallExpr
                   | ValID
CallExpr          -> ValID(ArgsList)
ArgsList          -> ValID ArgsListTail
                   | ε
ArgsListTail      -> , ValID ArgsListTail
                   | ε

OrValue           ->  or |  ||
AndValue          -> and |  &&
NotValue          -> not |   !
CompValue         ->  == |  != |   > |   < |  >= |  <=
AddValue          ->   + |   -
MultValue         ->   * |   / |   % | mod



ValID             -> NewID (ArrayTail | .ValID | ε)
NewID             -> `ID`
ArrayTail         -> [Expr] ArrayTail
                   | ε
```
