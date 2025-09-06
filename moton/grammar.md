```
Program           -> SeperateStatement*
SeperateStatement -> Statement EndStatement
EndStatement      -> V_NEWLINE
                   | V_EOF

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

IfState           -> if Expr, Statement* ElseIfTail end
ElseIfTail        -> else if Expr, Statement* ElseIfTail
                   | ElseTail
ElseTail          -> else, Statement*
                   | ε

ForState          -> for ('(' | ε) ForHeader (')' | ε), Statement* end
ForHeader         -> ForHeaderInit; Expr; ForHeaderEnd
                   | ForHeaderInit to Expr
ForHeaderInit     -> LetState
                   | InitState
ForHeaderEnd      -> IncDecState
                   | InitState

ForeachState      -> foreach let NewID in ValID, Statement* end

WhileState        -> while Expr, Statement* end

DefineState       -> define NewID(Params), Statement* end
Params            -> NewID ParamsList
                   | ε
ParamsList        -> , NewID ParamsList
                   | ε

CallState         -> call ValID(ArgsList)
ArgsList          -> ValID ArgsListTail
                   | ε
ArgsListTail      -> , ValID ArgsListTail
                   | ε

ReturnState       -> return Expr

IncDecState       -> inc ValID IncDecTail
                   | dec ValID IncDecTail
IncDecTail        -> by Expr
                   | ε

Expr              -> AndExpr ExprTail
ExprTail          -> OrValue Expr
                   | ε
AndExpr           -> NotExpr AndExprTail
AndExprTail       -> AndValue AndExpr
                   | ε
NotExpr           -> NotValue CompExpr
                   | CompExpr
CompExpr          -> AddExpr CompExprTail
CompExprTail      -> CompValue CompExpr
                   | ε
AddExpr           -> MultExpr AddExprTail
AddExprTail       -> AddValue AddExpr
                   | ε
MultExpr          -> FinalValue MultExprTail
MultExprTail      -> MultValue MultExpr
                   | ε
FinalValue        -> (Expr)
                   | ValID
                   | literal
                   | CallState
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