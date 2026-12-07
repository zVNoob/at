// A Bison parser, made by GNU Bison 3.8.2.

// Skeleton implementation for Bison LALR(1) parsers in C++

// Copyright (C) 2002-2015, 2018-2021 Free Software Foundation, Inc.

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// As a special exception, you may create a larger work that contains
// part or all of the Bison parser skeleton and distribute that work
// under terms of your choice, so long as that work isn't itself a
// parser generator using the skeleton or a modified version thereof
// as a parser skeleton.  Alternatively, if you modify or redistribute
// the parser skeleton itself, you may (at your option) remove this
// special exception, which will cause the skeleton and the resulting
// Bison output files to be licensed under the GNU General Public
// License without this special exception.

// This special exception was added by the Free Software Foundation in
// version 2.2 of Bison.

// DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
// especially those whose name start with YY_ or yy_.  They are
// private implementation details that can be changed or removed.





#include "ast_parser.hpp"




#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> // FIXME: INFRINGES ON USER NAME SPACE.
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif


// Whether we are compiled with exception support.
#ifndef YY_EXCEPTIONS
# if defined __GNUC__ && !defined __EXCEPTIONS
#  define YY_EXCEPTIONS 0
# else
#  define YY_EXCEPTIONS 1
# endif
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K].location)
/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

# ifndef YYLLOC_DEFAULT
#  define YYLLOC_DEFAULT(Current, Rhs, N)                               \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).begin  = YYRHSLOC (Rhs, 1).begin;                   \
          (Current).end    = YYRHSLOC (Rhs, N).end;                     \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).begin = (Current).end = YYRHSLOC (Rhs, 0).end;      \
        }                                                               \
    while (false)
# endif


// Enable debugging if requested.
#if YYDEBUG

// A pseudo ostream that takes yydebug_ into account.
# define YYCDEBUG if (yydebug_) (*yycdebug_)

# define YY_SYMBOL_PRINT(Title, Symbol)         \
  do {                                          \
    if (yydebug_)                               \
    {                                           \
      *yycdebug_ << Title << ' ';               \
      yy_print_ (*yycdebug_, Symbol);           \
      *yycdebug_ << '\n';                       \
    }                                           \
  } while (false)

# define YY_REDUCE_PRINT(Rule)          \
  do {                                  \
    if (yydebug_)                       \
      yy_reduce_print_ (Rule);          \
  } while (false)

# define YY_STACK_PRINT()               \
  do {                                  \
    if (yydebug_)                       \
      yy_stack_print_ ();                \
  } while (false)

#else // !YYDEBUG

# define YYCDEBUG if (false) std::cerr
# define YY_SYMBOL_PRINT(Title, Symbol)  YY_USE (Symbol)
# define YY_REDUCE_PRINT(Rule)           static_cast<void> (0)
# define YY_STACK_PRINT()                static_cast<void> (0)

#endif // !YYDEBUG

#define yyerrok         (yyerrstatus_ = 0)
#define yyclearin       (yyla.clear ())

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYRECOVERING()  (!!yyerrstatus_)

#line 6 "src/syntax.ast.y"
namespace parser {
#line 137 "src/generated/ast_parser.cpp"

  /// Build a parser object.
  Parser::Parser ()
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr)
#else

#endif
  {}

  Parser::~Parser ()
  {}

  Parser::syntax_error::~syntax_error () YY_NOEXCEPT YY_NOTHROW
  {}

  /*---------.
  | symbol.  |
  `---------*/

  // basic_symbol.
  template <typename Base>
  Parser::basic_symbol<Base>::basic_symbol (const basic_symbol& that)
    : Base (that)
    , value ()
    , location (that.location)
  {
    switch (this->kind ())
    {
      case symbol_kind::S_INTEGER: // INTEGER
      case symbol_kind::S_DECIMAL: // DECIMAL
      case symbol_kind::S_STRING: // STRING
      case symbol_kind::S_IMPORT: // IMPORT
      case symbol_kind::S_IDENTIFIER: // IDENTIFIER
      case symbol_kind::S_SCOPE: // "::"
      case symbol_kind::S_TEMPLATE_OPEN: // "<|"
      case symbol_kind::S_TEMPLATE_CLOSE: // "|>"
      case symbol_kind::S_OROR: // "||"
      case symbol_kind::S_ANDAND: // "&&"
      case symbol_kind::S_XORXOR: // "^^"
      case symbol_kind::S_LE: // "<="
      case symbol_kind::S_EQEQ: // "=="
      case symbol_kind::S_GE: // ">="
      case symbol_kind::S_NE: // "!="
      case symbol_kind::S_CONSTRUCT_OPEN: // "<{"
      case symbol_kind::S_CONSTRUCT_CLOSE: // "}>"
      case symbol_kind::S_ARROW: // "->"
      case symbol_kind::S_FUNPTR: // "@?"
      case symbol_kind::S_RETURN: // "@<"
      case symbol_kind::S_CONTINUE: // "$^"
      case symbol_kind::S_BREAK: // "$!"
      case symbol_kind::S_SELF_FUNC: // "@$"
      case symbol_kind::S_SELF_CLASS: // "#$"
      case symbol_kind::S_DOT_SELF: // ".$"
      case symbol_kind::S_PROT: // "^:"
      case symbol_kind::S_PRIV: // "~:"
      case symbol_kind::S_CONST_PUB: // "!:"
      case symbol_kind::S_CONST_PROT: // "!^:"
      case symbol_kind::S_CONST_PRIV: // "!~:"
      case symbol_kind::S_ALIAS_PUBLIC: // ":="
      case symbol_kind::S_ALIAS_PRIVATE: // "!:="
      case symbol_kind::S_OVERLOAD: // "^="
      case symbol_kind::S_36_: // '+'
      case symbol_kind::S_37_: // '-'
      case symbol_kind::S_38_: // '*'
      case symbol_kind::S_39_: // '/'
      case symbol_kind::S_40_: // '%'
      case symbol_kind::S_41_: // '^'
      case symbol_kind::S_42_: // '|'
      case symbol_kind::S_43_: // '&'
      case symbol_kind::S_44_: // '<'
      case symbol_kind::S_45_: // '>'
      case symbol_kind::S_46_: // ':'
      case symbol_kind::S_47_: // '='
      case symbol_kind::S_48_: // '?'
      case symbol_kind::S_49_: // '['
      case symbol_kind::S_50_: // ']'
      case symbol_kind::S_51_: // '('
      case symbol_kind::S_52_: // ')'
      case symbol_kind::S_53_: // '{'
      case symbol_kind::S_54_: // '}'
      case symbol_kind::S_55_: // '.'
      case symbol_kind::S_56_: // '`'
      case symbol_kind::S_57_: // '!'
      case symbol_kind::S_58_: // '@'
      case symbol_kind::S_59_: // '#'
      case symbol_kind::S_60_: // '$'
      case symbol_kind::S_61_: // '~'
      case symbol_kind::S_62_: // ','
      case symbol_kind::S_63_: // ';'
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_func_arg_declare: // func_arg_declare
      case symbol_kind::S_func_arg_declare_list: // func_arg_declare_list
      case symbol_kind::S_expr_list: // expr_list
      case symbol_kind::S_type: // type
      case symbol_kind::S_base_type: // base_type
      case symbol_kind::S_complex_type: // complex_type
      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_enum: // enum
      case symbol_kind::S_enum_list: // enum_list
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
      case symbol_kind::S_unwrap_stmt: // unwrap_stmt
      case symbol_kind::S_unwrap_stmt_list: // unwrap_stmt_list
      case symbol_kind::S_tuple: // tuple
      case symbol_kind::S_id_tuple_list: // id_tuple_list
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_scope: // scope
      case symbol_kind::S_start: // start
        value.copy< at::AstPtr > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

  }




  template <typename Base>
  Parser::symbol_kind_type
  Parser::basic_symbol<Base>::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }


  template <typename Base>
  bool
  Parser::basic_symbol<Base>::empty () const YY_NOEXCEPT
  {
    return this->kind () == symbol_kind::S_YYEMPTY;
  }

  template <typename Base>
  void
  Parser::basic_symbol<Base>::move (basic_symbol& s)
  {
    super_type::move (s);
    switch (this->kind ())
    {
      case symbol_kind::S_INTEGER: // INTEGER
      case symbol_kind::S_DECIMAL: // DECIMAL
      case symbol_kind::S_STRING: // STRING
      case symbol_kind::S_IMPORT: // IMPORT
      case symbol_kind::S_IDENTIFIER: // IDENTIFIER
      case symbol_kind::S_SCOPE: // "::"
      case symbol_kind::S_TEMPLATE_OPEN: // "<|"
      case symbol_kind::S_TEMPLATE_CLOSE: // "|>"
      case symbol_kind::S_OROR: // "||"
      case symbol_kind::S_ANDAND: // "&&"
      case symbol_kind::S_XORXOR: // "^^"
      case symbol_kind::S_LE: // "<="
      case symbol_kind::S_EQEQ: // "=="
      case symbol_kind::S_GE: // ">="
      case symbol_kind::S_NE: // "!="
      case symbol_kind::S_CONSTRUCT_OPEN: // "<{"
      case symbol_kind::S_CONSTRUCT_CLOSE: // "}>"
      case symbol_kind::S_ARROW: // "->"
      case symbol_kind::S_FUNPTR: // "@?"
      case symbol_kind::S_RETURN: // "@<"
      case symbol_kind::S_CONTINUE: // "$^"
      case symbol_kind::S_BREAK: // "$!"
      case symbol_kind::S_SELF_FUNC: // "@$"
      case symbol_kind::S_SELF_CLASS: // "#$"
      case symbol_kind::S_DOT_SELF: // ".$"
      case symbol_kind::S_PROT: // "^:"
      case symbol_kind::S_PRIV: // "~:"
      case symbol_kind::S_CONST_PUB: // "!:"
      case symbol_kind::S_CONST_PROT: // "!^:"
      case symbol_kind::S_CONST_PRIV: // "!~:"
      case symbol_kind::S_ALIAS_PUBLIC: // ":="
      case symbol_kind::S_ALIAS_PRIVATE: // "!:="
      case symbol_kind::S_OVERLOAD: // "^="
      case symbol_kind::S_36_: // '+'
      case symbol_kind::S_37_: // '-'
      case symbol_kind::S_38_: // '*'
      case symbol_kind::S_39_: // '/'
      case symbol_kind::S_40_: // '%'
      case symbol_kind::S_41_: // '^'
      case symbol_kind::S_42_: // '|'
      case symbol_kind::S_43_: // '&'
      case symbol_kind::S_44_: // '<'
      case symbol_kind::S_45_: // '>'
      case symbol_kind::S_46_: // ':'
      case symbol_kind::S_47_: // '='
      case symbol_kind::S_48_: // '?'
      case symbol_kind::S_49_: // '['
      case symbol_kind::S_50_: // ']'
      case symbol_kind::S_51_: // '('
      case symbol_kind::S_52_: // ')'
      case symbol_kind::S_53_: // '{'
      case symbol_kind::S_54_: // '}'
      case symbol_kind::S_55_: // '.'
      case symbol_kind::S_56_: // '`'
      case symbol_kind::S_57_: // '!'
      case symbol_kind::S_58_: // '@'
      case symbol_kind::S_59_: // '#'
      case symbol_kind::S_60_: // '$'
      case symbol_kind::S_61_: // '~'
      case symbol_kind::S_62_: // ','
      case symbol_kind::S_63_: // ';'
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_func_arg_declare: // func_arg_declare
      case symbol_kind::S_func_arg_declare_list: // func_arg_declare_list
      case symbol_kind::S_expr_list: // expr_list
      case symbol_kind::S_type: // type
      case symbol_kind::S_base_type: // base_type
      case symbol_kind::S_complex_type: // complex_type
      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_enum: // enum
      case symbol_kind::S_enum_list: // enum_list
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
      case symbol_kind::S_unwrap_stmt: // unwrap_stmt
      case symbol_kind::S_unwrap_stmt_list: // unwrap_stmt_list
      case symbol_kind::S_tuple: // tuple
      case symbol_kind::S_id_tuple_list: // id_tuple_list
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_scope: // scope
      case symbol_kind::S_start: // start
        value.move< at::AstPtr > (YY_MOVE (s.value));
        break;

      default:
        break;
    }

    location = YY_MOVE (s.location);
  }

  // by_kind.
  Parser::by_kind::by_kind () YY_NOEXCEPT
    : kind_ (symbol_kind::S_YYEMPTY)
  {}

#if 201103L <= YY_CPLUSPLUS
  Parser::by_kind::by_kind (by_kind&& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {
    that.clear ();
  }
#endif

  Parser::by_kind::by_kind (const by_kind& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {}

  Parser::by_kind::by_kind (token_kind_type t) YY_NOEXCEPT
    : kind_ (yytranslate_ (t))
  {}



  void
  Parser::by_kind::clear () YY_NOEXCEPT
  {
    kind_ = symbol_kind::S_YYEMPTY;
  }

  void
  Parser::by_kind::move (by_kind& that)
  {
    kind_ = that.kind_;
    that.clear ();
  }

  Parser::symbol_kind_type
  Parser::by_kind::kind () const YY_NOEXCEPT
  {
    return kind_;
  }


  Parser::symbol_kind_type
  Parser::by_kind::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }



  // by_state.
  Parser::by_state::by_state () YY_NOEXCEPT
    : state (empty_state)
  {}

  Parser::by_state::by_state (const by_state& that) YY_NOEXCEPT
    : state (that.state)
  {}

  void
  Parser::by_state::clear () YY_NOEXCEPT
  {
    state = empty_state;
  }

  void
  Parser::by_state::move (by_state& that)
  {
    state = that.state;
    that.clear ();
  }

  Parser::by_state::by_state (state_type s) YY_NOEXCEPT
    : state (s)
  {}

  Parser::symbol_kind_type
  Parser::by_state::kind () const YY_NOEXCEPT
  {
    if (state == empty_state)
      return symbol_kind::S_YYEMPTY;
    else
      return YY_CAST (symbol_kind_type, yystos_[+state]);
  }

  Parser::stack_symbol_type::stack_symbol_type ()
  {}

  Parser::stack_symbol_type::stack_symbol_type (YY_RVREF (stack_symbol_type) that)
    : super_type (YY_MOVE (that.state), YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_INTEGER: // INTEGER
      case symbol_kind::S_DECIMAL: // DECIMAL
      case symbol_kind::S_STRING: // STRING
      case symbol_kind::S_IMPORT: // IMPORT
      case symbol_kind::S_IDENTIFIER: // IDENTIFIER
      case symbol_kind::S_SCOPE: // "::"
      case symbol_kind::S_TEMPLATE_OPEN: // "<|"
      case symbol_kind::S_TEMPLATE_CLOSE: // "|>"
      case symbol_kind::S_OROR: // "||"
      case symbol_kind::S_ANDAND: // "&&"
      case symbol_kind::S_XORXOR: // "^^"
      case symbol_kind::S_LE: // "<="
      case symbol_kind::S_EQEQ: // "=="
      case symbol_kind::S_GE: // ">="
      case symbol_kind::S_NE: // "!="
      case symbol_kind::S_CONSTRUCT_OPEN: // "<{"
      case symbol_kind::S_CONSTRUCT_CLOSE: // "}>"
      case symbol_kind::S_ARROW: // "->"
      case symbol_kind::S_FUNPTR: // "@?"
      case symbol_kind::S_RETURN: // "@<"
      case symbol_kind::S_CONTINUE: // "$^"
      case symbol_kind::S_BREAK: // "$!"
      case symbol_kind::S_SELF_FUNC: // "@$"
      case symbol_kind::S_SELF_CLASS: // "#$"
      case symbol_kind::S_DOT_SELF: // ".$"
      case symbol_kind::S_PROT: // "^:"
      case symbol_kind::S_PRIV: // "~:"
      case symbol_kind::S_CONST_PUB: // "!:"
      case symbol_kind::S_CONST_PROT: // "!^:"
      case symbol_kind::S_CONST_PRIV: // "!~:"
      case symbol_kind::S_ALIAS_PUBLIC: // ":="
      case symbol_kind::S_ALIAS_PRIVATE: // "!:="
      case symbol_kind::S_OVERLOAD: // "^="
      case symbol_kind::S_36_: // '+'
      case symbol_kind::S_37_: // '-'
      case symbol_kind::S_38_: // '*'
      case symbol_kind::S_39_: // '/'
      case symbol_kind::S_40_: // '%'
      case symbol_kind::S_41_: // '^'
      case symbol_kind::S_42_: // '|'
      case symbol_kind::S_43_: // '&'
      case symbol_kind::S_44_: // '<'
      case symbol_kind::S_45_: // '>'
      case symbol_kind::S_46_: // ':'
      case symbol_kind::S_47_: // '='
      case symbol_kind::S_48_: // '?'
      case symbol_kind::S_49_: // '['
      case symbol_kind::S_50_: // ']'
      case symbol_kind::S_51_: // '('
      case symbol_kind::S_52_: // ')'
      case symbol_kind::S_53_: // '{'
      case symbol_kind::S_54_: // '}'
      case symbol_kind::S_55_: // '.'
      case symbol_kind::S_56_: // '`'
      case symbol_kind::S_57_: // '!'
      case symbol_kind::S_58_: // '@'
      case symbol_kind::S_59_: // '#'
      case symbol_kind::S_60_: // '$'
      case symbol_kind::S_61_: // '~'
      case symbol_kind::S_62_: // ','
      case symbol_kind::S_63_: // ';'
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_func_arg_declare: // func_arg_declare
      case symbol_kind::S_func_arg_declare_list: // func_arg_declare_list
      case symbol_kind::S_expr_list: // expr_list
      case symbol_kind::S_type: // type
      case symbol_kind::S_base_type: // base_type
      case symbol_kind::S_complex_type: // complex_type
      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_enum: // enum
      case symbol_kind::S_enum_list: // enum_list
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
      case symbol_kind::S_unwrap_stmt: // unwrap_stmt
      case symbol_kind::S_unwrap_stmt_list: // unwrap_stmt_list
      case symbol_kind::S_tuple: // tuple
      case symbol_kind::S_id_tuple_list: // id_tuple_list
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_scope: // scope
      case symbol_kind::S_start: // start
        value.YY_MOVE_OR_COPY< at::AstPtr > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

#if 201103L <= YY_CPLUSPLUS
    // that is emptied.
    that.state = empty_state;
#endif
  }

  Parser::stack_symbol_type::stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) that)
    : super_type (s, YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_INTEGER: // INTEGER
      case symbol_kind::S_DECIMAL: // DECIMAL
      case symbol_kind::S_STRING: // STRING
      case symbol_kind::S_IMPORT: // IMPORT
      case symbol_kind::S_IDENTIFIER: // IDENTIFIER
      case symbol_kind::S_SCOPE: // "::"
      case symbol_kind::S_TEMPLATE_OPEN: // "<|"
      case symbol_kind::S_TEMPLATE_CLOSE: // "|>"
      case symbol_kind::S_OROR: // "||"
      case symbol_kind::S_ANDAND: // "&&"
      case symbol_kind::S_XORXOR: // "^^"
      case symbol_kind::S_LE: // "<="
      case symbol_kind::S_EQEQ: // "=="
      case symbol_kind::S_GE: // ">="
      case symbol_kind::S_NE: // "!="
      case symbol_kind::S_CONSTRUCT_OPEN: // "<{"
      case symbol_kind::S_CONSTRUCT_CLOSE: // "}>"
      case symbol_kind::S_ARROW: // "->"
      case symbol_kind::S_FUNPTR: // "@?"
      case symbol_kind::S_RETURN: // "@<"
      case symbol_kind::S_CONTINUE: // "$^"
      case symbol_kind::S_BREAK: // "$!"
      case symbol_kind::S_SELF_FUNC: // "@$"
      case symbol_kind::S_SELF_CLASS: // "#$"
      case symbol_kind::S_DOT_SELF: // ".$"
      case symbol_kind::S_PROT: // "^:"
      case symbol_kind::S_PRIV: // "~:"
      case symbol_kind::S_CONST_PUB: // "!:"
      case symbol_kind::S_CONST_PROT: // "!^:"
      case symbol_kind::S_CONST_PRIV: // "!~:"
      case symbol_kind::S_ALIAS_PUBLIC: // ":="
      case symbol_kind::S_ALIAS_PRIVATE: // "!:="
      case symbol_kind::S_OVERLOAD: // "^="
      case symbol_kind::S_36_: // '+'
      case symbol_kind::S_37_: // '-'
      case symbol_kind::S_38_: // '*'
      case symbol_kind::S_39_: // '/'
      case symbol_kind::S_40_: // '%'
      case symbol_kind::S_41_: // '^'
      case symbol_kind::S_42_: // '|'
      case symbol_kind::S_43_: // '&'
      case symbol_kind::S_44_: // '<'
      case symbol_kind::S_45_: // '>'
      case symbol_kind::S_46_: // ':'
      case symbol_kind::S_47_: // '='
      case symbol_kind::S_48_: // '?'
      case symbol_kind::S_49_: // '['
      case symbol_kind::S_50_: // ']'
      case symbol_kind::S_51_: // '('
      case symbol_kind::S_52_: // ')'
      case symbol_kind::S_53_: // '{'
      case symbol_kind::S_54_: // '}'
      case symbol_kind::S_55_: // '.'
      case symbol_kind::S_56_: // '`'
      case symbol_kind::S_57_: // '!'
      case symbol_kind::S_58_: // '@'
      case symbol_kind::S_59_: // '#'
      case symbol_kind::S_60_: // '$'
      case symbol_kind::S_61_: // '~'
      case symbol_kind::S_62_: // ','
      case symbol_kind::S_63_: // ';'
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_func_arg_declare: // func_arg_declare
      case symbol_kind::S_func_arg_declare_list: // func_arg_declare_list
      case symbol_kind::S_expr_list: // expr_list
      case symbol_kind::S_type: // type
      case symbol_kind::S_base_type: // base_type
      case symbol_kind::S_complex_type: // complex_type
      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_enum: // enum
      case symbol_kind::S_enum_list: // enum_list
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
      case symbol_kind::S_unwrap_stmt: // unwrap_stmt
      case symbol_kind::S_unwrap_stmt_list: // unwrap_stmt_list
      case symbol_kind::S_tuple: // tuple
      case symbol_kind::S_id_tuple_list: // id_tuple_list
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_scope: // scope
      case symbol_kind::S_start: // start
        value.move< at::AstPtr > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

    // that is emptied.
    that.kind_ = symbol_kind::S_YYEMPTY;
  }

#if YY_CPLUSPLUS < 201103L
  Parser::stack_symbol_type&
  Parser::stack_symbol_type::operator= (const stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_INTEGER: // INTEGER
      case symbol_kind::S_DECIMAL: // DECIMAL
      case symbol_kind::S_STRING: // STRING
      case symbol_kind::S_IMPORT: // IMPORT
      case symbol_kind::S_IDENTIFIER: // IDENTIFIER
      case symbol_kind::S_SCOPE: // "::"
      case symbol_kind::S_TEMPLATE_OPEN: // "<|"
      case symbol_kind::S_TEMPLATE_CLOSE: // "|>"
      case symbol_kind::S_OROR: // "||"
      case symbol_kind::S_ANDAND: // "&&"
      case symbol_kind::S_XORXOR: // "^^"
      case symbol_kind::S_LE: // "<="
      case symbol_kind::S_EQEQ: // "=="
      case symbol_kind::S_GE: // ">="
      case symbol_kind::S_NE: // "!="
      case symbol_kind::S_CONSTRUCT_OPEN: // "<{"
      case symbol_kind::S_CONSTRUCT_CLOSE: // "}>"
      case symbol_kind::S_ARROW: // "->"
      case symbol_kind::S_FUNPTR: // "@?"
      case symbol_kind::S_RETURN: // "@<"
      case symbol_kind::S_CONTINUE: // "$^"
      case symbol_kind::S_BREAK: // "$!"
      case symbol_kind::S_SELF_FUNC: // "@$"
      case symbol_kind::S_SELF_CLASS: // "#$"
      case symbol_kind::S_DOT_SELF: // ".$"
      case symbol_kind::S_PROT: // "^:"
      case symbol_kind::S_PRIV: // "~:"
      case symbol_kind::S_CONST_PUB: // "!:"
      case symbol_kind::S_CONST_PROT: // "!^:"
      case symbol_kind::S_CONST_PRIV: // "!~:"
      case symbol_kind::S_ALIAS_PUBLIC: // ":="
      case symbol_kind::S_ALIAS_PRIVATE: // "!:="
      case symbol_kind::S_OVERLOAD: // "^="
      case symbol_kind::S_36_: // '+'
      case symbol_kind::S_37_: // '-'
      case symbol_kind::S_38_: // '*'
      case symbol_kind::S_39_: // '/'
      case symbol_kind::S_40_: // '%'
      case symbol_kind::S_41_: // '^'
      case symbol_kind::S_42_: // '|'
      case symbol_kind::S_43_: // '&'
      case symbol_kind::S_44_: // '<'
      case symbol_kind::S_45_: // '>'
      case symbol_kind::S_46_: // ':'
      case symbol_kind::S_47_: // '='
      case symbol_kind::S_48_: // '?'
      case symbol_kind::S_49_: // '['
      case symbol_kind::S_50_: // ']'
      case symbol_kind::S_51_: // '('
      case symbol_kind::S_52_: // ')'
      case symbol_kind::S_53_: // '{'
      case symbol_kind::S_54_: // '}'
      case symbol_kind::S_55_: // '.'
      case symbol_kind::S_56_: // '`'
      case symbol_kind::S_57_: // '!'
      case symbol_kind::S_58_: // '@'
      case symbol_kind::S_59_: // '#'
      case symbol_kind::S_60_: // '$'
      case symbol_kind::S_61_: // '~'
      case symbol_kind::S_62_: // ','
      case symbol_kind::S_63_: // ';'
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_func_arg_declare: // func_arg_declare
      case symbol_kind::S_func_arg_declare_list: // func_arg_declare_list
      case symbol_kind::S_expr_list: // expr_list
      case symbol_kind::S_type: // type
      case symbol_kind::S_base_type: // base_type
      case symbol_kind::S_complex_type: // complex_type
      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_enum: // enum
      case symbol_kind::S_enum_list: // enum_list
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
      case symbol_kind::S_unwrap_stmt: // unwrap_stmt
      case symbol_kind::S_unwrap_stmt_list: // unwrap_stmt_list
      case symbol_kind::S_tuple: // tuple
      case symbol_kind::S_id_tuple_list: // id_tuple_list
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_scope: // scope
      case symbol_kind::S_start: // start
        value.copy< at::AstPtr > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    return *this;
  }

  Parser::stack_symbol_type&
  Parser::stack_symbol_type::operator= (stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_INTEGER: // INTEGER
      case symbol_kind::S_DECIMAL: // DECIMAL
      case symbol_kind::S_STRING: // STRING
      case symbol_kind::S_IMPORT: // IMPORT
      case symbol_kind::S_IDENTIFIER: // IDENTIFIER
      case symbol_kind::S_SCOPE: // "::"
      case symbol_kind::S_TEMPLATE_OPEN: // "<|"
      case symbol_kind::S_TEMPLATE_CLOSE: // "|>"
      case symbol_kind::S_OROR: // "||"
      case symbol_kind::S_ANDAND: // "&&"
      case symbol_kind::S_XORXOR: // "^^"
      case symbol_kind::S_LE: // "<="
      case symbol_kind::S_EQEQ: // "=="
      case symbol_kind::S_GE: // ">="
      case symbol_kind::S_NE: // "!="
      case symbol_kind::S_CONSTRUCT_OPEN: // "<{"
      case symbol_kind::S_CONSTRUCT_CLOSE: // "}>"
      case symbol_kind::S_ARROW: // "->"
      case symbol_kind::S_FUNPTR: // "@?"
      case symbol_kind::S_RETURN: // "@<"
      case symbol_kind::S_CONTINUE: // "$^"
      case symbol_kind::S_BREAK: // "$!"
      case symbol_kind::S_SELF_FUNC: // "@$"
      case symbol_kind::S_SELF_CLASS: // "#$"
      case symbol_kind::S_DOT_SELF: // ".$"
      case symbol_kind::S_PROT: // "^:"
      case symbol_kind::S_PRIV: // "~:"
      case symbol_kind::S_CONST_PUB: // "!:"
      case symbol_kind::S_CONST_PROT: // "!^:"
      case symbol_kind::S_CONST_PRIV: // "!~:"
      case symbol_kind::S_ALIAS_PUBLIC: // ":="
      case symbol_kind::S_ALIAS_PRIVATE: // "!:="
      case symbol_kind::S_OVERLOAD: // "^="
      case symbol_kind::S_36_: // '+'
      case symbol_kind::S_37_: // '-'
      case symbol_kind::S_38_: // '*'
      case symbol_kind::S_39_: // '/'
      case symbol_kind::S_40_: // '%'
      case symbol_kind::S_41_: // '^'
      case symbol_kind::S_42_: // '|'
      case symbol_kind::S_43_: // '&'
      case symbol_kind::S_44_: // '<'
      case symbol_kind::S_45_: // '>'
      case symbol_kind::S_46_: // ':'
      case symbol_kind::S_47_: // '='
      case symbol_kind::S_48_: // '?'
      case symbol_kind::S_49_: // '['
      case symbol_kind::S_50_: // ']'
      case symbol_kind::S_51_: // '('
      case symbol_kind::S_52_: // ')'
      case symbol_kind::S_53_: // '{'
      case symbol_kind::S_54_: // '}'
      case symbol_kind::S_55_: // '.'
      case symbol_kind::S_56_: // '`'
      case symbol_kind::S_57_: // '!'
      case symbol_kind::S_58_: // '@'
      case symbol_kind::S_59_: // '#'
      case symbol_kind::S_60_: // '$'
      case symbol_kind::S_61_: // '~'
      case symbol_kind::S_62_: // ','
      case symbol_kind::S_63_: // ';'
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_func_arg_declare: // func_arg_declare
      case symbol_kind::S_func_arg_declare_list: // func_arg_declare_list
      case symbol_kind::S_expr_list: // expr_list
      case symbol_kind::S_type: // type
      case symbol_kind::S_base_type: // base_type
      case symbol_kind::S_complex_type: // complex_type
      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_enum: // enum
      case symbol_kind::S_enum_list: // enum_list
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
      case symbol_kind::S_unwrap_stmt: // unwrap_stmt
      case symbol_kind::S_unwrap_stmt_list: // unwrap_stmt_list
      case symbol_kind::S_tuple: // tuple
      case symbol_kind::S_id_tuple_list: // id_tuple_list
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_scope: // scope
      case symbol_kind::S_start: // start
        value.move< at::AstPtr > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    // that is emptied.
    that.state = empty_state;
    return *this;
  }
#endif

  template <typename Base>
  void
  Parser::yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const
  {
    if (yymsg)
      YY_SYMBOL_PRINT (yymsg, yysym);
  }

#if YYDEBUG
  template <typename Base>
  void
  Parser::yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const
  {
    std::ostream& yyoutput = yyo;
    YY_USE (yyoutput);
    if (yysym.empty ())
      yyo << "empty symbol";
    else
      {
        symbol_kind_type yykind = yysym.kind ();
        yyo << (yykind < YYNTOKENS ? "token" : "nterm")
            << ' ' << yysym.name () << " ("
            << yysym.location << ": ";
        YY_USE (yykind);
        yyo << ')';
      }
  }
#endif

  void
  Parser::yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym)
  {
    if (m)
      YY_SYMBOL_PRINT (m, sym);
    yystack_.push (YY_MOVE (sym));
  }

  void
  Parser::yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym)
  {
#if 201103L <= YY_CPLUSPLUS
    yypush_ (m, stack_symbol_type (s, std::move (sym)));
#else
    stack_symbol_type ss (s, sym);
    yypush_ (m, ss);
#endif
  }

  void
  Parser::yypop_ (int n) YY_NOEXCEPT
  {
    yystack_.pop (n);
  }

#if YYDEBUG
  std::ostream&
  Parser::debug_stream () const
  {
    return *yycdebug_;
  }

  void
  Parser::set_debug_stream (std::ostream& o)
  {
    yycdebug_ = &o;
  }


  Parser::debug_level_type
  Parser::debug_level () const
  {
    return yydebug_;
  }

  void
  Parser::set_debug_level (debug_level_type l)
  {
    yydebug_ = l;
  }
#endif // YYDEBUG

  Parser::state_type
  Parser::yy_lr_goto_state_ (state_type yystate, int yysym)
  {
    int yyr = yypgoto_[yysym - YYNTOKENS] + yystate;
    if (0 <= yyr && yyr <= yylast_ && yycheck_[yyr] == yystate)
      return yytable_[yyr];
    else
      return yydefgoto_[yysym - YYNTOKENS];
  }

  bool
  Parser::yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  Parser::yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yytable_ninf_;
  }

  int
  Parser::operator() ()
  {
    return parse ();
  }

  int
  Parser::parse ()
  {
    int yyn;
    /// Length of the RHS of the rule being reduced.
    int yylen = 0;

    // Error handling.
    int yynerrs_ = 0;
    int yyerrstatus_ = 0;

    /// The lookahead symbol.
    symbol_type yyla;

    /// The locations where the error started and ended.
    stack_symbol_type yyerror_range[3];

    /// The return value of parse ().
    int yyresult;

#if YY_EXCEPTIONS
    try
#endif // YY_EXCEPTIONS
      {
    YYCDEBUG << "Starting parse\n";


    /* Initialize the stack.  The initial state will be set in
       yynewstate, since the latter expects the semantical and the
       location values to have been already stored, initialize these
       stacks with a primary value.  */
    yystack_.clear ();
    yypush_ (YY_NULLPTR, 0, YY_MOVE (yyla));

  /*-----------------------------------------------.
  | yynewstate -- push a new symbol on the stack.  |
  `-----------------------------------------------*/
  yynewstate:
    YYCDEBUG << "Entering state " << int (yystack_[0].state) << '\n';
    YY_STACK_PRINT ();

    // Accept?
    if (yystack_[0].state == yyfinal_)
      YYACCEPT;

    goto yybackup;


  /*-----------.
  | yybackup.  |
  `-----------*/
  yybackup:
    // Try to take a decision without lookahead.
    yyn = yypact_[+yystack_[0].state];
    if (yy_pact_value_is_default_ (yyn))
      goto yydefault;

    // Read a lookahead token.
    if (yyla.empty ())
      {
        YYCDEBUG << "Reading a token\n";
#if YY_EXCEPTIONS
        try
#endif // YY_EXCEPTIONS
          {
            yyla.kind_ = yytranslate_ (yylex (&yyla.value, &yyla.location));
          }
#if YY_EXCEPTIONS
        catch (const syntax_error& yyexc)
          {
            YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
            error (yyexc);
            goto yyerrlab1;
          }
#endif // YY_EXCEPTIONS
      }
    YY_SYMBOL_PRINT ("Next token is", yyla);

    if (yyla.kind () == symbol_kind::S_YYerror)
    {
      // The scanner already issued an error message, process directly
      // to error recovery.  But do not keep the error token as
      // lookahead, it is too special and may lead us to an endless
      // loop in error recovery. */
      yyla.kind_ = symbol_kind::S_YYUNDEF;
      goto yyerrlab1;
    }

    /* If the proper action on seeing token YYLA.TYPE is to reduce or
       to detect an error, take that action.  */
    yyn += yyla.kind ();
    if (yyn < 0 || yylast_ < yyn || yycheck_[yyn] != yyla.kind ())
      {
        goto yydefault;
      }

    // Reduce or error.
    yyn = yytable_[yyn];
    if (yyn <= 0)
      {
        if (yy_table_value_is_error_ (yyn))
          goto yyerrlab;
        yyn = -yyn;
        goto yyreduce;
      }

    // Count tokens shifted since error; after three, turn off error status.
    if (yyerrstatus_)
      --yyerrstatus_;

    // Shift the lookahead token.
    yypush_ ("Shifting", state_type (yyn), YY_MOVE (yyla));
    goto yynewstate;


  /*-----------------------------------------------------------.
  | yydefault -- do the default action for the current state.  |
  `-----------------------------------------------------------*/
  yydefault:
    yyn = yydefact_[+yystack_[0].state];
    if (yyn == 0)
      goto yyerrlab;
    goto yyreduce;


  /*-----------------------------.
  | yyreduce -- do a reduction.  |
  `-----------------------------*/
  yyreduce:
    yylen = yyr2_[yyn];
    {
      stack_symbol_type yylhs;
      yylhs.state = yy_lr_goto_state_ (yystack_[yylen].state, yyr1_[yyn]);
      /* Variants are always initialized to an empty instance of the
         correct type. The default '$$ = $1' action is NOT applied
         when using variants.  */
      switch (yyr1_[yyn])
    {
      case symbol_kind::S_INTEGER: // INTEGER
      case symbol_kind::S_DECIMAL: // DECIMAL
      case symbol_kind::S_STRING: // STRING
      case symbol_kind::S_IMPORT: // IMPORT
      case symbol_kind::S_IDENTIFIER: // IDENTIFIER
      case symbol_kind::S_SCOPE: // "::"
      case symbol_kind::S_TEMPLATE_OPEN: // "<|"
      case symbol_kind::S_TEMPLATE_CLOSE: // "|>"
      case symbol_kind::S_OROR: // "||"
      case symbol_kind::S_ANDAND: // "&&"
      case symbol_kind::S_XORXOR: // "^^"
      case symbol_kind::S_LE: // "<="
      case symbol_kind::S_EQEQ: // "=="
      case symbol_kind::S_GE: // ">="
      case symbol_kind::S_NE: // "!="
      case symbol_kind::S_CONSTRUCT_OPEN: // "<{"
      case symbol_kind::S_CONSTRUCT_CLOSE: // "}>"
      case symbol_kind::S_ARROW: // "->"
      case symbol_kind::S_FUNPTR: // "@?"
      case symbol_kind::S_RETURN: // "@<"
      case symbol_kind::S_CONTINUE: // "$^"
      case symbol_kind::S_BREAK: // "$!"
      case symbol_kind::S_SELF_FUNC: // "@$"
      case symbol_kind::S_SELF_CLASS: // "#$"
      case symbol_kind::S_DOT_SELF: // ".$"
      case symbol_kind::S_PROT: // "^:"
      case symbol_kind::S_PRIV: // "~:"
      case symbol_kind::S_CONST_PUB: // "!:"
      case symbol_kind::S_CONST_PROT: // "!^:"
      case symbol_kind::S_CONST_PRIV: // "!~:"
      case symbol_kind::S_ALIAS_PUBLIC: // ":="
      case symbol_kind::S_ALIAS_PRIVATE: // "!:="
      case symbol_kind::S_OVERLOAD: // "^="
      case symbol_kind::S_36_: // '+'
      case symbol_kind::S_37_: // '-'
      case symbol_kind::S_38_: // '*'
      case symbol_kind::S_39_: // '/'
      case symbol_kind::S_40_: // '%'
      case symbol_kind::S_41_: // '^'
      case symbol_kind::S_42_: // '|'
      case symbol_kind::S_43_: // '&'
      case symbol_kind::S_44_: // '<'
      case symbol_kind::S_45_: // '>'
      case symbol_kind::S_46_: // ':'
      case symbol_kind::S_47_: // '='
      case symbol_kind::S_48_: // '?'
      case symbol_kind::S_49_: // '['
      case symbol_kind::S_50_: // ']'
      case symbol_kind::S_51_: // '('
      case symbol_kind::S_52_: // ')'
      case symbol_kind::S_53_: // '{'
      case symbol_kind::S_54_: // '}'
      case symbol_kind::S_55_: // '.'
      case symbol_kind::S_56_: // '`'
      case symbol_kind::S_57_: // '!'
      case symbol_kind::S_58_: // '@'
      case symbol_kind::S_59_: // '#'
      case symbol_kind::S_60_: // '$'
      case symbol_kind::S_61_: // '~'
      case symbol_kind::S_62_: // ','
      case symbol_kind::S_63_: // ';'
      case symbol_kind::S_expr: // expr
      case symbol_kind::S_func_arg_declare: // func_arg_declare
      case symbol_kind::S_func_arg_declare_list: // func_arg_declare_list
      case symbol_kind::S_expr_list: // expr_list
      case symbol_kind::S_type: // type
      case symbol_kind::S_base_type: // base_type
      case symbol_kind::S_complex_type: // complex_type
      case symbol_kind::S_type_list: // type_list
      case symbol_kind::S_enum: // enum
      case symbol_kind::S_enum_list: // enum_list
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
      case symbol_kind::S_unwrap_stmt: // unwrap_stmt
      case symbol_kind::S_unwrap_stmt_list: // unwrap_stmt_list
      case symbol_kind::S_tuple: // tuple
      case symbol_kind::S_id_tuple_list: // id_tuple_list
      case symbol_kind::S_stmt: // stmt
      case symbol_kind::S_scope: // scope
      case symbol_kind::S_start: // start
        yylhs.value.emplace< at::AstPtr > ();
        break;

      default:
        break;
    }


      // Default location.
      {
        stack_type::slice range (yystack_, yylen);
        YYLLOC_DEFAULT (yylhs.location, range, yylen);
        yyerror_range[1].location = yylhs.location;
      }

      // Perform the reduction.
      YY_REDUCE_PRINT (yyn);
#if YY_EXCEPTIONS
      try
#endif // YY_EXCEPTIONS
        {
          switch (yyn)
            {
  case 2: // expr: INTEGER
#line 87 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1241 "src/generated/ast_parser.cpp"
    break;

  case 3: // expr: "@$"
#line 88 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1247 "src/generated/ast_parser.cpp"
    break;

  case 4: // expr: "#$"
#line 89 "src/syntax.ast.y"
                 { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1253 "src/generated/ast_parser.cpp"
    break;

  case 5: // expr: DECIMAL
#line 90 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1259 "src/generated/ast_parser.cpp"
    break;

  case 6: // expr: STRING
#line 91 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1265 "src/generated/ast_parser.cpp"
    break;

  case 7: // expr: IDENTIFIER
#line 92 "src/syntax.ast.y"
                 { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1271 "src/generated/ast_parser.cpp"
    break;

  case 8: // expr: IMPORT
#line 93 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1277 "src/generated/ast_parser.cpp"
    break;

  case 9: // expr: expr '+' expr
#line 94 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1283 "src/generated/ast_parser.cpp"
    break;

  case 10: // expr: expr '-' expr
#line 95 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1289 "src/generated/ast_parser.cpp"
    break;

  case 11: // expr: expr '*' expr
#line 96 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1295 "src/generated/ast_parser.cpp"
    break;

  case 12: // expr: expr '/' expr
#line 97 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1301 "src/generated/ast_parser.cpp"
    break;

  case 13: // expr: expr '%' expr
#line 98 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1307 "src/generated/ast_parser.cpp"
    break;

  case 14: // expr: expr '^' expr
#line 99 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1313 "src/generated/ast_parser.cpp"
    break;

  case 15: // expr: expr '|' expr
#line 100 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1319 "src/generated/ast_parser.cpp"
    break;

  case 16: // expr: expr '&' expr
#line 101 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1325 "src/generated/ast_parser.cpp"
    break;

  case 17: // expr: expr '?' expr ':' expr
#line 102 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1331 "src/generated/ast_parser.cpp"
    break;

  case 18: // expr: expr '<' expr
#line 103 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1337 "src/generated/ast_parser.cpp"
    break;

  case 19: // expr: expr '>' expr
#line 104 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1343 "src/generated/ast_parser.cpp"
    break;

  case 20: // expr: expr "<=" expr
#line 105 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1349 "src/generated/ast_parser.cpp"
    break;

  case 21: // expr: expr ">=" expr
#line 106 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1355 "src/generated/ast_parser.cpp"
    break;

  case 22: // expr: expr "==" expr
#line 107 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1361 "src/generated/ast_parser.cpp"
    break;

  case 23: // expr: expr "!=" expr
#line 108 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1367 "src/generated/ast_parser.cpp"
    break;

  case 24: // expr: '-' expr
#line 109 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1373 "src/generated/ast_parser.cpp"
    break;

  case 25: // expr: '!' expr
#line 110 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1379 "src/generated/ast_parser.cpp"
    break;

  case 26: // expr: expr "||" expr
#line 111 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1385 "src/generated/ast_parser.cpp"
    break;

  case 27: // expr: expr "&&" expr
#line 112 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1391 "src/generated/ast_parser.cpp"
    break;

  case 28: // expr: expr "^^" expr
#line 113 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1397 "src/generated/ast_parser.cpp"
    break;

  case 29: // expr: '(' expr ')'
#line 114 "src/syntax.ast.y"
                   { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1403 "src/generated/ast_parser.cpp"
    break;

  case 30: // expr: expr '.' IDENTIFIER
#line 115 "src/syntax.ast.y"
                          { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1409 "src/generated/ast_parser.cpp"
    break;

  case 31: // expr: expr ".$" IDENTIFIER '(' expr_list ')'
#line 116 "src/syntax.ast.y"
                                             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1415 "src/generated/ast_parser.cpp"
    break;

  case 32: // expr: expr '(' expr_list ')'
#line 117 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1421 "src/generated/ast_parser.cpp"
    break;

  case 33: // expr: expr '[' expr_list ']'
#line 118 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1427 "src/generated/ast_parser.cpp"
    break;

  case 34: // expr: '[' expr_list ']'
#line 119 "src/syntax.ast.y"
                        { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1433 "src/generated/ast_parser.cpp"
    break;

  case 35: // expr: IDENTIFIER "<{" expr_list "}>"
#line 120 "src/syntax.ast.y"
                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1439 "src/generated/ast_parser.cpp"
    break;

  case 36: // expr: complex_type "<{" expr_list "}>"
#line 121 "src/syntax.ast.y"
                                       { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1445 "src/generated/ast_parser.cpp"
    break;

  case 37: // expr: '@' '(' func_arg_declare_list ')' '{' scope '}'
#line 122 "src/syntax.ast.y"
                                                      { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1451 "src/generated/ast_parser.cpp"
    break;

  case 38: // expr: '@' '(' func_arg_declare_list ')' "->" '(' type ')' '{' scope '}'
#line 123 "src/syntax.ast.y"
                                                                        { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[10].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[10].value.as < at::AstPtr > ()); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1457 "src/generated/ast_parser.cpp"
    break;

  case 39: // expr: '&' expr
#line 124 "src/syntax.ast.y"
               { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1463 "src/generated/ast_parser.cpp"
    break;

  case 40: // func_arg_declare: IDENTIFIER
#line 126 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1469 "src/generated/ast_parser.cpp"
    break;

  case 41: // func_arg_declare: IDENTIFIER '=' expr
#line 127 "src/syntax.ast.y"
                                      { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1475 "src/generated/ast_parser.cpp"
    break;

  case 42: // func_arg_declare: IDENTIFIER ':' type
#line 128 "src/syntax.ast.y"
                                      { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1481 "src/generated/ast_parser.cpp"
    break;

  case 43: // func_arg_declare: IDENTIFIER ':' type '=' expr
#line 129 "src/syntax.ast.y"
                                               { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1487 "src/generated/ast_parser.cpp"
    break;

  case 44: // func_arg_declare_list: %empty
#line 132 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare_list_empty", "", {yylhs.location.begin.line, yylhs.location.begin.column}); }
#line 1493 "src/generated/ast_parser.cpp"
    break;

  case 45: // func_arg_declare_list: func_arg_declare
#line 135 "src/syntax.ast.y"
                                        { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1499 "src/generated/ast_parser.cpp"
    break;

  case 46: // func_arg_declare_list: func_arg_declare_list ',' func_arg_declare
#line 136 "src/syntax.ast.y"
                                                                  { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1505 "src/generated/ast_parser.cpp"
    break;

  case 47: // expr_list: %empty
#line 138 "src/syntax.ast.y"
                  { yylhs.value.as < at::AstPtr > () = at::makeNode("expr_list_empty", "", {yylhs.location.begin.line, yylhs.location.begin.column}); }
#line 1511 "src/generated/ast_parser.cpp"
    break;

  case 48: // expr_list: expr
#line 139 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("expr_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1517 "src/generated/ast_parser.cpp"
    break;

  case 49: // expr_list: expr_list ',' expr
#line 140 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("expr_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1523 "src/generated/ast_parser.cpp"
    break;

  case 50: // type: base_type
#line 142 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1529 "src/generated/ast_parser.cpp"
    break;

  case 51: // type: type "::" IDENTIFIER
#line 143 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1535 "src/generated/ast_parser.cpp"
    break;

  case 52: // base_type: IDENTIFIER
#line 145 "src/syntax.ast.y"
                                        { yylhs.value.as < at::AstPtr > () = at::makeNode("base_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1541 "src/generated/ast_parser.cpp"
    break;

  case 53: // base_type: complex_type
#line 146 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("base_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1547 "src/generated/ast_parser.cpp"
    break;

  case 54: // base_type: '%' '{' enum_list '}'
#line 147 "src/syntax.ast.y"
                                 { yylhs.value.as < at::AstPtr > () = at::makeNode("base_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); }
#line 1553 "src/generated/ast_parser.cpp"
    break;

  case 55: // complex_type: '`' expr '`'
#line 149 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1559 "src/generated/ast_parser.cpp"
    break;

  case 56: // complex_type: IDENTIFIER "<|" template_arg_list "|>"
#line 150 "src/syntax.ast.y"
                                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1565 "src/generated/ast_parser.cpp"
    break;

  case 57: // complex_type: anonymous_template "<|" template_arg_list "|>"
#line 151 "src/syntax.ast.y"
                                                             { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1571 "src/generated/ast_parser.cpp"
    break;

  case 58: // complex_type: "@?" '(' func_arg_declare_list ')'
#line 152 "src/syntax.ast.y"
                                                 { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1577 "src/generated/ast_parser.cpp"
    break;

  case 59: // complex_type: "@?" '(' func_arg_declare_list ')' "->" '(' type ')'
#line 153 "src/syntax.ast.y"
                                                                   { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1583 "src/generated/ast_parser.cpp"
    break;

  case 60: // complex_type: '*' type
#line 154 "src/syntax.ast.y"
                       { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1589 "src/generated/ast_parser.cpp"
    break;

  case 61: // complex_type: class
#line 155 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1595 "src/generated/ast_parser.cpp"
    break;

  case 62: // type_list: type
#line 157 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("type_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1601 "src/generated/ast_parser.cpp"
    break;

  case 63: // type_list: type_list ',' type
#line 158 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("type_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1607 "src/generated/ast_parser.cpp"
    break;

  case 64: // enum: IDENTIFIER ':' type
#line 161 "src/syntax.ast.y"
                          { yylhs.value.as < at::AstPtr > () = at::makeNode("enum", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1613 "src/generated/ast_parser.cpp"
    break;

  case 65: // enum: IDENTIFIER
#line 162 "src/syntax.ast.y"
                  { yylhs.value.as < at::AstPtr > () = at::makeNode("enum", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1619 "src/generated/ast_parser.cpp"
    break;

  case 66: // enum_list: enum
#line 164 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("enum_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1625 "src/generated/ast_parser.cpp"
    break;

  case 67: // enum_list: enum_list ',' enum
#line 165 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("enum_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1631 "src/generated/ast_parser.cpp"
    break;

  case 68: // class: '#' '(' func_arg_declare_list ')' '{' scope '}'
#line 167 "src/syntax.ast.y"
                                                       { yylhs.value.as < at::AstPtr > () = at::makeNode("class", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1637 "src/generated/ast_parser.cpp"
    break;

  case 69: // class: '#' '(' func_arg_declare_list ')' ':' type_list '{' scope '}'
#line 168 "src/syntax.ast.y"
                                                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("class", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1643 "src/generated/ast_parser.cpp"
    break;

  case 70: // template_arg_declare_list: IDENTIFIER
#line 170 "src/syntax.ast.y"
                                      { yylhs.value.as < at::AstPtr > () = at::makeNode("template_arg_declare_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1649 "src/generated/ast_parser.cpp"
    break;

  case 71: // template_arg_declare_list: template_arg_declare_list ',' IDENTIFIER
#line 171 "src/syntax.ast.y"
                                                                    { yylhs.value.as < at::AstPtr > () = at::makeNode("template_arg_declare_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1655 "src/generated/ast_parser.cpp"
    break;

  case 72: // template_arg_list: type
#line 173 "src/syntax.ast.y"
                        { yylhs.value.as < at::AstPtr > () = at::makeNode("template_arg_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1661 "src/generated/ast_parser.cpp"
    break;

  case 73: // template_arg_list: template_arg_list ',' type
#line 174 "src/syntax.ast.y"
                                              { yylhs.value.as < at::AstPtr > () = at::makeNode("template_arg_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1667 "src/generated/ast_parser.cpp"
    break;

  case 74: // anonymous_template: "<|" template_arg_declare_list "|>" "@?" '(' func_arg_declare_list ')'
#line 177 "src/syntax.ast.y"
                                                                                           { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1673 "src/generated/ast_parser.cpp"
    break;

  case 75: // anonymous_template: "<|" template_arg_declare_list "|>" "@?" '(' func_arg_declare_list ')' "->" type
#line 178 "src/syntax.ast.y"
                                                                                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1679 "src/generated/ast_parser.cpp"
    break;

  case 76: // anonymous_template: "<|" template_arg_declare_list "|>" class
#line 179 "src/syntax.ast.y"
                                                              { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1685 "src/generated/ast_parser.cpp"
    break;

  case 77: // anonymous_template: "<|" template_arg_declare_list "|>" '@' '(' func_arg_declare_list ')' '{' scope '}'
#line 180 "src/syntax.ast.y"
                                                                                                        { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1691 "src/generated/ast_parser.cpp"
    break;

  case 78: // anonymous_template: "<|" template_arg_declare_list "|>" '@' '(' func_arg_declare_list ')' "->" '(' type ')' '{' scope '}'
#line 181 "src/syntax.ast.y"
                                                                                                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[13].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[13].value.as < at::AstPtr > ()); if (yystack_[12].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[12].value.as < at::AstPtr > ()); if (yystack_[11].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[11].value.as < at::AstPtr > ()); if (yystack_[10].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[10].value.as < at::AstPtr > ()); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1697 "src/generated/ast_parser.cpp"
    break;

  case 79: // declare: ':'
#line 183 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1703 "src/generated/ast_parser.cpp"
    break;

  case 80: // declare: "^:"
#line 184 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1709 "src/generated/ast_parser.cpp"
    break;

  case 81: // declare: "~:"
#line 185 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1715 "src/generated/ast_parser.cpp"
    break;

  case 82: // declare: "!:"
#line 186 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1721 "src/generated/ast_parser.cpp"
    break;

  case 83: // declare: "!^:"
#line 187 "src/syntax.ast.y"
               { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1727 "src/generated/ast_parser.cpp"
    break;

  case 84: // declare: "!~:"
#line 188 "src/syntax.ast.y"
               { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1733 "src/generated/ast_parser.cpp"
    break;

  case 85: // cast_stmt: IDENTIFIER ':' expr "->" type
#line 190 "src/syntax.ast.y"
                                         { yylhs.value.as < at::AstPtr > () = at::makeNode("cast_stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1739 "src/generated/ast_parser.cpp"
    break;

  case 86: // cast_stmt: IDENTIFIER ':' expr "->" '.' IDENTIFIER
#line 191 "src/syntax.ast.y"
                                                   { yylhs.value.as < at::AstPtr > () = at::makeNode("cast_stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1745 "src/generated/ast_parser.cpp"
    break;

  case 87: // cast_stmt_list: cast_stmt
#line 193 "src/syntax.ast.y"
                          { yylhs.value.as < at::AstPtr > () = at::makeNode("cast_stmt_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1751 "src/generated/ast_parser.cpp"
    break;

  case 88: // cast_stmt_list: cast_stmt_list ',' cast_stmt
#line 194 "src/syntax.ast.y"
                                             { yylhs.value.as < at::AstPtr > () = at::makeNode("cast_stmt_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1757 "src/generated/ast_parser.cpp"
    break;

  case 89: // unwrap_stmt: IDENTIFIER ':' expr
#line 197 "src/syntax.ast.y"
                                 { yylhs.value.as < at::AstPtr > () = at::makeNode("unwrap_stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1763 "src/generated/ast_parser.cpp"
    break;

  case 90: // unwrap_stmt_list: unwrap_stmt
#line 199 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("unwrap_stmt_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1769 "src/generated/ast_parser.cpp"
    break;

  case 91: // unwrap_stmt_list: unwrap_stmt_list ',' unwrap_stmt
#line 200 "src/syntax.ast.y"
                                                   { yylhs.value.as < at::AstPtr > () = at::makeNode("unwrap_stmt_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1775 "src/generated/ast_parser.cpp"
    break;

  case 92: // tuple: expr ',' expr
#line 202 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("tuple", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1781 "src/generated/ast_parser.cpp"
    break;

  case 93: // tuple: tuple ',' expr
#line 203 "src/syntax.ast.y"
                      { yylhs.value.as < at::AstPtr > () = at::makeNode("tuple", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1787 "src/generated/ast_parser.cpp"
    break;

  case 94: // id_tuple_list: IDENTIFIER ',' IDENTIFIER
#line 205 "src/syntax.ast.y"
                                         { yylhs.value.as < at::AstPtr > () = at::makeNode("id_tuple_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1793 "src/generated/ast_parser.cpp"
    break;

  case 95: // id_tuple_list: id_tuple_list ',' IDENTIFIER
#line 206 "src/syntax.ast.y"
                                            { yylhs.value.as < at::AstPtr > () = at::makeNode("id_tuple_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1799 "src/generated/ast_parser.cpp"
    break;

  case 96: // stmt: %empty
#line 208 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt_empty", "", {yylhs.location.begin.line, yylhs.location.begin.column}); }
#line 1805 "src/generated/ast_parser.cpp"
    break;

  case 97: // stmt: "@<" expr
#line 209 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1811 "src/generated/ast_parser.cpp"
    break;

  case 98: // stmt: "@<"
#line 210 "src/syntax.ast.y"
           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1817 "src/generated/ast_parser.cpp"
    break;

  case 99: // stmt: "$^"
#line 211 "src/syntax.ast.y"
           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1823 "src/generated/ast_parser.cpp"
    break;

  case 100: // stmt: "$!"
#line 212 "src/syntax.ast.y"
           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1829 "src/generated/ast_parser.cpp"
    break;

  case 101: // stmt: expr
#line 213 "src/syntax.ast.y"
           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1835 "src/generated/ast_parser.cpp"
    break;

  case 102: // stmt: expr '=' expr
#line 214 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1841 "src/generated/ast_parser.cpp"
    break;

  case 103: // stmt: expr "^=" expr
#line 215 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1847 "src/generated/ast_parser.cpp"
    break;

  case 104: // stmt: tuple '=' tuple
#line 216 "src/syntax.ast.y"
                      { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1853 "src/generated/ast_parser.cpp"
    break;

  case 105: // stmt: IDENTIFIER declare expr
#line 217 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1859 "src/generated/ast_parser.cpp"
    break;

  case 106: // stmt: '(' id_tuple_list ')' declare tuple
#line 218 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1865 "src/generated/ast_parser.cpp"
    break;

  case 107: // stmt: IDENTIFIER declare type '=' expr
#line 219 "src/syntax.ast.y"
                                       { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1871 "src/generated/ast_parser.cpp"
    break;

  case 108: // stmt: IDENTIFIER declare type '@' INTEGER
#line 220 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1877 "src/generated/ast_parser.cpp"
    break;

  case 109: // stmt: IDENTIFIER ":=" type
#line 221 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1883 "src/generated/ast_parser.cpp"
    break;

  case 110: // stmt: IDENTIFIER "!:=" type
#line 222 "src/syntax.ast.y"
                            { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1889 "src/generated/ast_parser.cpp"
    break;

  case 111: // stmt: IDENTIFIER ":=" anonymous_template
#line 223 "src/syntax.ast.y"
                                         { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1895 "src/generated/ast_parser.cpp"
    break;

  case 112: // stmt: IDENTIFIER "!:=" anonymous_template
#line 224 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1901 "src/generated/ast_parser.cpp"
    break;

  case 113: // stmt: '{' scope '}'
#line 225 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1907 "src/generated/ast_parser.cpp"
    break;

  case 114: // stmt: expr '?' '{' scope '}'
#line 226 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1913 "src/generated/ast_parser.cpp"
    break;

  case 115: // stmt: expr '?' '{' scope '}' ':' '{' scope '}'
#line 227 "src/syntax.ast.y"
                                               { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1919 "src/generated/ast_parser.cpp"
    break;

  case 116: // stmt: '$' '(' expr ')' '{' scope '}'
#line 228 "src/syntax.ast.y"
                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1925 "src/generated/ast_parser.cpp"
    break;

  case 117: // stmt: '$' '(' IDENTIFIER ':' expr ')' '{' scope '}'
#line 229 "src/syntax.ast.y"
                                                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1931 "src/generated/ast_parser.cpp"
    break;

  case 118: // stmt: '*' '(' unwrap_stmt_list ')' '{' scope '}'
#line 230 "src/syntax.ast.y"
                                                 { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1937 "src/generated/ast_parser.cpp"
    break;

  case 119: // stmt: '*' '(' expr_list ')' '{' scope '}'
#line 231 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1943 "src/generated/ast_parser.cpp"
    break;

  case 120: // stmt: '*' '(' unwrap_stmt_list ')' '{' scope '}' ':' '{' scope '}'
#line 232 "src/syntax.ast.y"
                                                                   { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[10].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[10].value.as < at::AstPtr > ()); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1949 "src/generated/ast_parser.cpp"
    break;

  case 121: // stmt: '*' '(' expr_list ')' '{' scope '}' ':' '{' scope '}'
#line 233 "src/syntax.ast.y"
                                                            { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[10].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[10].value.as < at::AstPtr > ()); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1955 "src/generated/ast_parser.cpp"
    break;

  case 122: // stmt: '?' '(' cast_stmt_list ')' '{' scope '}'
#line 234 "src/syntax.ast.y"
                                               { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1961 "src/generated/ast_parser.cpp"
    break;

  case 123: // stmt: '?' '(' cast_stmt_list ')' '{' scope '}' ':' '{' scope '}'
#line 235 "src/syntax.ast.y"
                                                                 { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[10].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[10].value.as < at::AstPtr > ()); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1967 "src/generated/ast_parser.cpp"
    break;

  case 124: // stmt: '+' "^=" expr
#line 236 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1973 "src/generated/ast_parser.cpp"
    break;

  case 125: // stmt: '-' "^=" expr
#line 237 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1979 "src/generated/ast_parser.cpp"
    break;

  case 126: // stmt: '*' "^=" expr
#line 238 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1985 "src/generated/ast_parser.cpp"
    break;

  case 127: // stmt: '/' "^=" expr
#line 239 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1991 "src/generated/ast_parser.cpp"
    break;

  case 128: // stmt: '%' "^=" expr
#line 240 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1997 "src/generated/ast_parser.cpp"
    break;

  case 129: // stmt: '^' "^=" expr
#line 241 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2003 "src/generated/ast_parser.cpp"
    break;

  case 130: // stmt: '&' "^=" expr
#line 242 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2009 "src/generated/ast_parser.cpp"
    break;

  case 131: // stmt: '|' "^=" expr
#line 243 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2015 "src/generated/ast_parser.cpp"
    break;

  case 132: // stmt: "||" "^=" expr
#line 244 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2021 "src/generated/ast_parser.cpp"
    break;

  case 133: // stmt: "&&" "^=" expr
#line 245 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2027 "src/generated/ast_parser.cpp"
    break;

  case 134: // stmt: "^^" "^=" expr
#line 246 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2033 "src/generated/ast_parser.cpp"
    break;

  case 135: // stmt: "==" "^=" expr
#line 247 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2039 "src/generated/ast_parser.cpp"
    break;

  case 136: // stmt: "<=" "^=" expr
#line 248 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2045 "src/generated/ast_parser.cpp"
    break;

  case 137: // stmt: '<' "^=" expr
#line 249 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2051 "src/generated/ast_parser.cpp"
    break;

  case 138: // scope: %empty
#line 250 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("scope_empty", "", {yylhs.location.begin.line, yylhs.location.begin.column}); }
#line 2057 "src/generated/ast_parser.cpp"
    break;

  case 139: // scope: scope stmt ';'
#line 251 "src/syntax.ast.y"
                      { yylhs.value.as < at::AstPtr > () = at::makeNode("scope", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 2063 "src/generated/ast_parser.cpp"
    break;

  case 140: // start: scope
#line 253 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("start", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); at::g_parse_result = yylhs.value.as < at::AstPtr > (); }
#line 2069 "src/generated/ast_parser.cpp"
    break;


#line 2073 "src/generated/ast_parser.cpp"

            default:
              break;
            }
        }
#if YY_EXCEPTIONS
      catch (const syntax_error& yyexc)
        {
          YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
          error (yyexc);
          YYERROR;
        }
#endif // YY_EXCEPTIONS
      YY_SYMBOL_PRINT ("-> $$ =", yylhs);
      yypop_ (yylen);
      yylen = 0;

      // Shift the result of the reduction.
      yypush_ (YY_NULLPTR, YY_MOVE (yylhs));
    }
    goto yynewstate;


  /*--------------------------------------.
  | yyerrlab -- here on detecting error.  |
  `--------------------------------------*/
  yyerrlab:
    // If not already recovering from an error, report this error.
    if (!yyerrstatus_)
      {
        ++yynerrs_;
        context yyctx (*this, yyla);
        std::string msg = yysyntax_error_ (yyctx);
        error (yyla.location, YY_MOVE (msg));
      }


    yyerror_range[1].location = yyla.location;
    if (yyerrstatus_ == 3)
      {
        /* If just tried and failed to reuse lookahead token after an
           error, discard it.  */

        // Return failure if at end of input.
        if (yyla.kind () == symbol_kind::S_YYEOF)
          YYABORT;
        else if (!yyla.empty ())
          {
            yy_destroy_ ("Error: discarding", yyla);
            yyla.clear ();
          }
      }

    // Else will try to reuse lookahead token after shifting the error token.
    goto yyerrlab1;


  /*---------------------------------------------------.
  | yyerrorlab -- error raised explicitly by YYERROR.  |
  `---------------------------------------------------*/
  yyerrorlab:
    /* Pacify compilers when the user code never invokes YYERROR and
       the label yyerrorlab therefore never appears in user code.  */
    if (false)
      YYERROR;

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYERROR.  */
    yypop_ (yylen);
    yylen = 0;
    YY_STACK_PRINT ();
    goto yyerrlab1;


  /*-------------------------------------------------------------.
  | yyerrlab1 -- common code for both syntax error and YYERROR.  |
  `-------------------------------------------------------------*/
  yyerrlab1:
    yyerrstatus_ = 3;   // Each real token shifted decrements this.
    // Pop stack until we find a state that shifts the error token.
    for (;;)
      {
        yyn = yypact_[+yystack_[0].state];
        if (!yy_pact_value_is_default_ (yyn))
          {
            yyn += symbol_kind::S_YYerror;
            if (0 <= yyn && yyn <= yylast_
                && yycheck_[yyn] == symbol_kind::S_YYerror)
              {
                yyn = yytable_[yyn];
                if (0 < yyn)
                  break;
              }
          }

        // Pop the current state because it cannot handle the error token.
        if (yystack_.size () == 1)
          YYABORT;

        yyerror_range[1].location = yystack_[0].location;
        yy_destroy_ ("Error: popping", yystack_[0]);
        yypop_ ();
        YY_STACK_PRINT ();
      }
    {
      stack_symbol_type error_token;

      yyerror_range[2].location = yyla.location;
      YYLLOC_DEFAULT (error_token.location, yyerror_range, 2);

      // Shift the error token.
      error_token.state = state_type (yyn);
      yypush_ ("Shifting", YY_MOVE (error_token));
    }
    goto yynewstate;


  /*-------------------------------------.
  | yyacceptlab -- YYACCEPT comes here.  |
  `-------------------------------------*/
  yyacceptlab:
    yyresult = 0;
    goto yyreturn;


  /*-----------------------------------.
  | yyabortlab -- YYABORT comes here.  |
  `-----------------------------------*/
  yyabortlab:
    yyresult = 1;
    goto yyreturn;


  /*-----------------------------------------------------.
  | yyreturn -- parsing is finished, return the result.  |
  `-----------------------------------------------------*/
  yyreturn:
    if (!yyla.empty ())
      yy_destroy_ ("Cleanup: discarding lookahead", yyla);

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYABORT or YYACCEPT.  */
    yypop_ (yylen);
    YY_STACK_PRINT ();
    while (1 < yystack_.size ())
      {
        yy_destroy_ ("Cleanup: popping", yystack_[0]);
        yypop_ ();
      }

    return yyresult;
  }
#if YY_EXCEPTIONS
    catch (...)
      {
        YYCDEBUG << "Exception caught: cleaning lookahead and stack\n";
        // Do not try to display the values of the reclaimed symbols,
        // as their printers might throw an exception.
        if (!yyla.empty ())
          yy_destroy_ (YY_NULLPTR, yyla);

        while (1 < yystack_.size ())
          {
            yy_destroy_ (YY_NULLPTR, yystack_[0]);
            yypop_ ();
          }
        throw;
      }
#endif // YY_EXCEPTIONS
  }

  void
  Parser::error (const syntax_error& yyexc)
  {
    error (yyexc.location, yyexc.what ());
  }

  const char *
  Parser::symbol_name (symbol_kind_type yysymbol)
  {
    static const char *const yy_sname[] =
    {
    "end of file", "error", "invalid token", "INTEGER", "DECIMAL", "STRING",
  "IMPORT", "IDENTIFIER", "::", "<|", "|>", "||", "&&", "^^", "<=", "==",
  ">=", "!=", "<{", "}>", "->", "@?", "@<", "$^", "$!", "@$", "#$", ".$",
  "^:", "~:", "!:", "!^:", "!~:", ":=", "!:=", "^=", "'+'", "'-'", "'*'",
  "'/'", "'%'", "'^'", "'|'", "'&'", "'<'", "'>'", "':'", "'='", "'?'",
  "'['", "']'", "'('", "')'", "'{'", "'}'", "'.'", "'`'", "'!'", "'@'",
  "'#'", "'$'", "'~'", "','", "';'", "TYPE_REDUCE", "UNARY", "$accept",
  "expr", "func_arg_declare", "func_arg_declare_list", "expr_list", "type",
  "base_type", "complex_type", "type_list", "enum", "enum_list", "class",
  "template_arg_declare_list", "template_arg_list", "anonymous_template",
  "declare", "cast_stmt", "cast_stmt_list", "unwrap_stmt",
  "unwrap_stmt_list", "tuple", "id_tuple_list", "stmt", "scope", "start", YY_NULLPTR
    };
    return yy_sname[yysymbol];
  }



  // Parser::context.
  Parser::context::context (const Parser& yyparser, const symbol_type& yyla)
    : yyparser_ (yyparser)
    , yyla_ (yyla)
  {}

  int
  Parser::context::expected_tokens (symbol_kind_type yyarg[], int yyargn) const
  {
    // Actual number of expected tokens
    int yycount = 0;

    const int yyn = yypact_[+yyparser_.yystack_[0].state];
    if (!yy_pact_value_is_default_ (yyn))
      {
        /* Start YYX at -YYN if negative to avoid negative indexes in
           YYCHECK.  In other words, skip the first -YYN actions for
           this state because they are default actions.  */
        const int yyxbegin = yyn < 0 ? -yyn : 0;
        // Stay within bounds of both yycheck and yytname.
        const int yychecklim = yylast_ - yyn + 1;
        const int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
        for (int yyx = yyxbegin; yyx < yyxend; ++yyx)
          if (yycheck_[yyx + yyn] == yyx && yyx != symbol_kind::S_YYerror
              && !yy_table_value_is_error_ (yytable_[yyx + yyn]))
            {
              if (!yyarg)
                ++yycount;
              else if (yycount == yyargn)
                return 0;
              else
                yyarg[yycount++] = YY_CAST (symbol_kind_type, yyx);
            }
      }

    if (yyarg && yycount == 0 && 0 < yyargn)
      yyarg[0] = symbol_kind::S_YYEMPTY;
    return yycount;
  }






  int
  Parser::yy_syntax_error_arguments_ (const context& yyctx,
                                                 symbol_kind_type yyarg[], int yyargn) const
  {
    /* There are many possibilities here to consider:
       - If this state is a consistent state with a default action, then
         the only way this function was invoked is if the default action
         is an error action.  In that case, don't check for expected
         tokens because there are none.
       - The only way there can be no lookahead present (in yyla) is
         if this state is a consistent state with a default action.
         Thus, detecting the absence of a lookahead is sufficient to
         determine that there is no unexpected or expected token to
         report.  In that case, just report a simple "syntax error".
       - Don't assume there isn't a lookahead just because this state is
         a consistent state with a default action.  There might have
         been a previous inconsistent state, consistent state with a
         non-default action, or user semantic action that manipulated
         yyla.  (However, yyla is currently not documented for users.)
       - Of course, the expected token list depends on states to have
         correct lookahead information, and it depends on the parser not
         to perform extra reductions after fetching a lookahead from the
         scanner and before detecting a syntax error.  Thus, state merging
         (from LALR or IELR) and default reductions corrupt the expected
         token list.  However, the list is correct for canonical LR with
         one exception: it will still contain any token that will not be
         accepted due to an error action in a later state.
    */

    if (!yyctx.lookahead ().empty ())
      {
        if (yyarg)
          yyarg[0] = yyctx.token ();
        int yyn = yyctx.expected_tokens (yyarg ? yyarg + 1 : yyarg, yyargn - 1);
        return yyn + 1;
      }
    return 0;
  }

  // Generate an error message.
  std::string
  Parser::yysyntax_error_ (const context& yyctx) const
  {
    // Its maximum.
    enum { YYARGS_MAX = 5 };
    // Arguments of yyformat.
    symbol_kind_type yyarg[YYARGS_MAX];
    int yycount = yy_syntax_error_arguments_ (yyctx, yyarg, YYARGS_MAX);

    char const* yyformat = YY_NULLPTR;
    switch (yycount)
      {
#define YYCASE_(N, S)                         \
        case N:                               \
          yyformat = S;                       \
        break
      default: // Avoid compiler warnings.
        YYCASE_ (0, YY_("syntax error"));
        YYCASE_ (1, YY_("syntax error, unexpected %s"));
        YYCASE_ (2, YY_("syntax error, unexpected %s, expecting %s"));
        YYCASE_ (3, YY_("syntax error, unexpected %s, expecting %s or %s"));
        YYCASE_ (4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
        YYCASE_ (5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
      }

    std::string yyres;
    // Argument number.
    std::ptrdiff_t yyi = 0;
    for (char const* yyp = yyformat; *yyp; ++yyp)
      if (yyp[0] == '%' && yyp[1] == 's' && yyi < yycount)
        {
          yyres += symbol_name (yyarg[yyi++]);
          ++yyp;
        }
      else
        yyres += *yyp;
    return yyres;
  }


  const signed char Parser::yypact_ninf_ = -125;

  const short Parser::yytable_ninf_ = -141;

  const short
  Parser::yypact_[] =
  {
    -125,    94,    76,  -125,  -125,  -125,  -125,   243,    80,    -8,
      54,    58,    78,    91,    89,  1590,  -125,  -125,  -125,  -125,
     106,  1454,     1,   109,   111,   114,   129,  1481,   135,   124,
    1590,  1617,  -125,  1590,  1590,   139,   140,   143,   169,   153,
    -125,   186,    26,   134,  -125,   118,  1590,  -125,  -125,  -125,
    -125,  -125,   118,   118,  -125,  1522,  -125,    -1,  1590,  1590,
    1590,  1590,  1590,   165,    31,  1590,   118,  1590,  1590,  2057,
    1590,  1590,    -7,   193,  1590,   168,  1658,  -125,  -125,  -125,
    1590,  1590,  1590,  1590,  1590,  2131,  1590,   215,  2057,    60,
      -3,  1832,    40,   418,  1786,    -7,   165,   165,  1685,  1590,
    1590,  1590,  1590,  1590,  1590,  1590,   216,  1590,  1590,  1590,
    1590,  1590,  1590,  1590,  1590,  1590,  1590,  1590,  1590,  1549,
    1590,  1590,   220,  1590,  1590,   118,  1590,  1590,  -125,   222,
       2,   -12,   222,   186,   222,   186,     8,  2057,    21,   153,
      25,   227,  2057,  2057,  2057,  2057,  2057,    82,  -125,    59,
    1590,  2057,  2057,  2057,   228,    44,   103,  -125,   105,   229,
    2057,  2057,  2057,  2057,  2057,  2057,   196,  -125,   116,  -125,
    1590,   237,  -125,   338,   239,  -125,  -125,   136,   137,    77,
    1877,  2099,  2099,  2099,   289,   289,   289,   289,   197,  2057,
     121,   121,    -7,    -7,    -7,  2131,  2131,  2131,   289,   289,
    2057,  -125,  1922,    62,   141,  -125,  2057,    23,     3,  1734,
     185,  2057,  -125,   118,  -125,  1590,   246,   200,   203,  -125,
    -125,   118,  1590,   236,   165,   212,  -125,   -11,  1590,   206,
     207,   255,  -125,  1590,   211,   215,  2057,  -125,  1590,  -125,
      27,   120,  1590,   213,  1590,   526,  1590,  -125,  -125,  -125,
    -125,   222,  2057,  -125,   165,   165,    20,  2057,   214,  -125,
     118,  -125,   228,  2057,  -125,  -125,   221,  -125,  1967,  -125,
    -125,   185,   218,  -125,   118,  -125,  2012,  -125,   163,   234,
    2057,   167,   176,  1590,   118,   222,  -125,   584,   642,    16,
     700,   118,   758,   222,   -18,   816,   232,   874,  -125,   233,
     261,    43,  2057,     6,   242,   244,   285,   222,   248,    22,
    -125,  -125,   118,  -125,  -125,  -125,  -125,   118,   247,  -125,
    -125,   253,   254,  -125,   260,   262,   932,   222,   990,  1048,
     222,   118,  1106,  -125,  -125,  -125,  -125,  -125,  -125,  -125,
      30,  -125,  1164,  1222,  1280,  1338,   264,  -125,  -125,  -125,
    -125,  -125,  1396,  -125
  };

  const unsigned char
  Parser::yydefact_[] =
  {
     138,    96,     0,     2,     5,     6,     8,     7,     0,     0,
       0,     0,     0,     0,     0,    98,    99,   100,     3,     4,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      47,     0,   138,     0,     0,     0,     0,     0,   101,     0,
      61,     0,     0,     0,     1,     0,    47,    80,    81,    82,
      83,    84,     0,     0,    79,     0,    70,     0,     0,     0,
       0,     0,     0,    44,     7,     0,     0,     0,     0,    97,
       0,     0,    24,    52,     0,     0,    47,    60,    50,    53,
       0,     0,     0,     0,     0,    39,     0,     0,    48,     0,
       7,     0,     0,    96,     0,    25,    44,    44,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      47,    47,     0,     0,    47,     0,     0,     0,   139,    72,
       0,     0,   109,   111,   110,   112,     7,   105,     0,    53,
       0,     0,   132,   133,   134,   136,   135,    40,    45,     0,
       0,   124,   125,   126,     0,     7,     0,    90,     0,     0,
     127,   128,   129,   131,   130,   137,     0,    87,     0,    34,
       0,     0,    29,     0,     0,   113,    55,     0,     0,     7,
       0,    26,    27,    28,    20,    22,    21,    23,     0,   103,
       9,    10,    11,    12,    13,    14,    15,    16,    18,    19,
     102,   138,     0,     0,     0,    30,    92,     0,     0,     0,
     104,    93,    56,     0,    35,     0,     0,     0,     0,    76,
      71,     0,     0,    58,     0,    65,    66,     0,     0,     0,
       0,     0,    51,     0,     0,     0,    49,    94,     0,    95,
       0,     0,     0,     0,    47,    96,     0,    33,    32,    36,
      57,    73,   107,   108,    44,    44,    42,    41,     0,    46,
       0,    54,     0,    89,   138,   138,     0,    91,     0,   138,
      88,   106,     0,   138,     0,   138,     0,   138,     0,   114,
      17,     0,     0,     0,     0,    64,    67,    96,    96,     0,
      96,     0,    96,    62,     0,    96,     0,    96,    31,     0,
      74,     0,    43,     0,   119,   118,     0,    85,   122,     0,
      37,   138,     0,    68,   138,   116,   138,     0,     0,   138,
      59,     0,     0,    86,     0,     0,    96,    63,    96,    96,
      75,     0,    96,   138,   138,   138,   138,    69,   117,   115,
       0,    77,    96,    96,    96,    96,     0,   121,   120,   123,
      38,   138,    96,    78
  };

  const short
  Parser::yypgoto_[] =
  {
    -125,   278,    71,   -92,   -43,   -34,  -125,   -21,  -125,    38,
    -125,   174,  -125,   195,    17,   145,    86,  -125,    92,  -125,
    -124,  -125,  -125,   -32,  -125
  };

  const short
  Parser::yydefgoto_[] =
  {
       0,    38,   148,   149,    89,    77,    78,    39,   294,   226,
     227,    40,    57,   130,    41,    55,   167,   168,   157,   158,
      42,    92,    43,     1,     2
  };

  const short
  Parser::yytable_[] =
  {
      93,    79,   210,   131,   177,   178,    45,   214,    73,   140,
       8,   129,   212,   250,   159,    46,   -52,    45,   132,   134,
     106,   138,    14,    73,    79,     8,    46,    58,   159,   159,
     159,    79,    79,   156,   139,   311,    74,    14,   159,    66,
      45,    75,   249,   261,   312,    79,   217,   272,   122,    46,
     170,   262,    76,    45,    66,   -52,    75,    33,   320,   171,
      36,   141,    46,   318,   213,   213,   -52,   283,   215,   133,
     135,   306,    33,   126,   325,    36,    44,   203,   204,   216,
     273,   207,   346,   218,    36,   170,    45,    56,   127,    59,
     228,   129,   173,    60,  -140,    46,   319,     3,     4,     5,
       6,     7,   174,     8,    79,     9,    10,    11,    12,    13,
     169,   223,   247,    61,   271,    14,    15,    16,    17,    18,
      19,   224,   170,   242,   170,    73,    62,     8,   221,   222,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    14,
      63,    70,    29,    30,    80,    31,    81,    32,   106,    82,
      33,    34,    35,    36,    37,   229,    66,   230,    75,   110,
     111,   112,   281,   282,    83,   170,   274,   231,   234,   245,
      86,   124,   147,   275,    33,    87,   122,    36,   235,   251,
      99,   100,   101,   102,   103,   104,   105,   256,   240,   241,
      96,    97,    79,   248,    98,   125,   106,   128,   224,   224,
      79,   278,    45,   170,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,   298,   118,   119,   120,   300,
     121,   154,   166,   188,   122,   170,   285,   205,   301,   224,
     159,   123,   287,   288,   220,   225,   232,   290,   224,    79,
     293,   292,   233,   295,   237,   297,   239,   127,   244,   253,
     303,   254,    45,    79,   255,   307,   258,   309,   260,   264,
     265,    46,   266,    79,   269,   284,   277,   228,    79,   291,
      79,    47,    48,    49,    50,    51,    52,    53,   327,   326,
     299,   317,   328,   330,   329,   314,   316,   332,   321,    54,
     322,    79,   323,    69,   324,   259,    79,   340,   331,    72,
     286,   342,   343,   344,   345,    85,   333,   334,    88,    91,
      79,    94,    95,   335,   219,   336,   106,   351,   238,   352,
     208,   270,     0,   267,    88,   108,   109,   110,   111,   112,
       0,     0,     0,   137,     0,     0,   142,   143,   144,   145,
     146,     0,     0,    72,   122,    85,    91,     0,   151,   152,
       0,     0,   153,     0,    88,     0,     0,     0,   160,   161,
     162,   163,   164,     0,   165,     0,    47,    48,    49,    50,
      51,     0,     0,     0,     0,     0,   180,   181,   182,   183,
     184,   185,   186,   187,    54,   189,   190,   191,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   202,    88,    88,
       0,   206,    88,     0,   209,   211,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     3,     4,     5,     6,     7,     0,     8,   202,     9,
      10,    11,    12,    13,     0,     0,     0,     0,     0,    14,
      15,    16,    17,    18,    19,     0,     0,     0,   236,     0,
       0,     0,     0,     0,    20,    21,    22,    23,    24,    25,
      26,    27,    28,     0,     0,     0,    29,    30,     0,    31,
       0,    32,   175,     0,    33,    34,    35,    36,    37,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   252,     0,     0,     0,     0,     0,     0,
     257,     0,     0,     0,     0,     0,   263,     0,     0,     0,
       0,   268,     0,     0,     0,     0,   209,     0,     0,     0,
     276,     0,    88,     0,   280,     0,     0,     0,     0,     3,
       4,     5,     6,     7,     0,     8,     0,     9,    10,    11,
      12,    13,     0,     0,     0,     0,     0,    14,    15,    16,
      17,    18,    19,     0,     0,     0,     0,     0,     0,     0,
       0,   302,    20,    21,    22,    23,    24,    25,    26,    27,
      28,     0,     0,     0,    29,    30,     0,    31,     0,    32,
     279,     0,    33,    34,    35,    36,    37,     3,     4,     5,
       6,     7,     0,     8,     0,     9,    10,    11,    12,    13,
       0,     0,     0,     0,     0,    14,    15,    16,    17,    18,
      19,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      20,    21,    22,    23,    24,    25,    26,    27,    28,     0,
       0,     0,    29,    30,     0,    31,     0,    32,   304,     0,
      33,    34,    35,    36,    37,     3,     4,     5,     6,     7,
       0,     8,     0,     9,    10,    11,    12,    13,     0,     0,
       0,     0,     0,    14,    15,    16,    17,    18,    19,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    20,    21,
      22,    23,    24,    25,    26,    27,    28,     0,     0,     0,
      29,    30,     0,    31,     0,    32,   305,     0,    33,    34,
      35,    36,    37,     3,     4,     5,     6,     7,     0,     8,
       0,     9,    10,    11,    12,    13,     0,     0,     0,     0,
       0,    14,    15,    16,    17,    18,    19,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    20,    21,    22,    23,
      24,    25,    26,    27,    28,     0,     0,     0,    29,    30,
       0,    31,     0,    32,   308,     0,    33,    34,    35,    36,
      37,     3,     4,     5,     6,     7,     0,     8,     0,     9,
      10,    11,    12,    13,     0,     0,     0,     0,     0,    14,
      15,    16,    17,    18,    19,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    20,    21,    22,    23,    24,    25,
      26,    27,    28,     0,     0,     0,    29,    30,     0,    31,
       0,    32,   310,     0,    33,    34,    35,    36,    37,     3,
       4,     5,     6,     7,     0,     8,     0,     9,    10,    11,
      12,    13,     0,     0,     0,     0,     0,    14,    15,    16,
      17,    18,    19,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    20,    21,    22,    23,    24,    25,    26,    27,
      28,     0,     0,     0,    29,    30,     0,    31,     0,    32,
     313,     0,    33,    34,    35,    36,    37,     3,     4,     5,
       6,     7,     0,     8,     0,     9,    10,    11,    12,    13,
       0,     0,     0,     0,     0,    14,    15,    16,    17,    18,
      19,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      20,    21,    22,    23,    24,    25,    26,    27,    28,     0,
       0,     0,    29,    30,     0,    31,     0,    32,   315,     0,
      33,    34,    35,    36,    37,     3,     4,     5,     6,     7,
       0,     8,     0,     9,    10,    11,    12,    13,     0,     0,
       0,     0,     0,    14,    15,    16,    17,    18,    19,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    20,    21,
      22,    23,    24,    25,    26,    27,    28,     0,     0,     0,
      29,    30,     0,    31,     0,    32,   337,     0,    33,    34,
      35,    36,    37,     3,     4,     5,     6,     7,     0,     8,
       0,     9,    10,    11,    12,    13,     0,     0,     0,     0,
       0,    14,    15,    16,    17,    18,    19,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    20,    21,    22,    23,
      24,    25,    26,    27,    28,     0,     0,     0,    29,    30,
       0,    31,     0,    32,   338,     0,    33,    34,    35,    36,
      37,     3,     4,     5,     6,     7,     0,     8,     0,     9,
      10,    11,    12,    13,     0,     0,     0,     0,     0,    14,
      15,    16,    17,    18,    19,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    20,    21,    22,    23,    24,    25,
      26,    27,    28,     0,     0,     0,    29,    30,     0,    31,
       0,    32,   339,     0,    33,    34,    35,    36,    37,     3,
       4,     5,     6,     7,     0,     8,     0,     9,    10,    11,
      12,    13,     0,     0,     0,     0,     0,    14,    15,    16,
      17,    18,    19,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    20,    21,    22,    23,    24,    25,    26,    27,
      28,     0,     0,     0,    29,    30,     0,    31,     0,    32,
     341,     0,    33,    34,    35,    36,    37,     3,     4,     5,
       6,     7,     0,     8,     0,     9,    10,    11,    12,    13,
       0,     0,     0,     0,     0,    14,    15,    16,    17,    18,
      19,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      20,    21,    22,    23,    24,    25,    26,    27,    28,     0,
       0,     0,    29,    30,     0,    31,     0,    32,   347,     0,
      33,    34,    35,    36,    37,     3,     4,     5,     6,     7,
       0,     8,     0,     9,    10,    11,    12,    13,     0,     0,
       0,     0,     0,    14,    15,    16,    17,    18,    19,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    20,    21,
      22,    23,    24,    25,    26,    27,    28,     0,     0,     0,
      29,    30,     0,    31,     0,    32,   348,     0,    33,    34,
      35,    36,    37,     3,     4,     5,     6,     7,     0,     8,
       0,     9,    10,    11,    12,    13,     0,     0,     0,     0,
       0,    14,    15,    16,    17,    18,    19,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    20,    21,    22,    23,
      24,    25,    26,    27,    28,     0,     0,     0,    29,    30,
       0,    31,     0,    32,   349,     0,    33,    34,    35,    36,
      37,     3,     4,     5,     6,     7,     0,     8,     0,     9,
      10,    11,    12,    13,     0,     0,     0,     0,     0,    14,
      15,    16,    17,    18,    19,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    20,    21,    22,    23,    24,    25,
      26,    27,    28,     0,     0,     0,    29,    30,     0,    31,
       0,    32,   350,     0,    33,    34,    35,    36,    37,     3,
       4,     5,     6,     7,     0,     8,     0,     9,    10,    11,
      12,    13,     0,     0,     0,     0,     0,    14,    15,    16,
      17,    18,    19,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    20,    21,    22,    23,    24,    25,    26,    27,
      28,     0,     0,     0,    29,    30,     0,    31,     0,    32,
     353,     0,    33,    34,    35,    36,    37,     3,     4,     5,
       6,    64,     0,     8,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    14,     0,     0,     0,    18,
      19,     0,     0,     0,     3,     4,     5,     6,    64,    71,
       8,    65,    66,     0,     0,     0,     0,    67,     0,     0,
       0,     0,    14,    30,     0,    68,    18,    19,     0,     0,
      33,    34,    35,    36,     0,     0,    84,     0,    65,    66,
       0,     0,     0,     0,    67,     3,     4,     5,     6,   136,
      30,     8,    68,     0,     0,     0,     0,    33,    34,    35,
      36,     0,     0,    14,     0,     0,     0,    18,    19,     0,
       0,     0,     3,     4,     5,     6,    64,     0,     8,    65,
      66,     0,    75,     0,     0,    67,     0,     0,     0,     0,
      14,    30,     0,    68,    18,    19,     0,     0,    33,    34,
      35,    36,     0,     0,     0,     0,    65,    66,     0,     0,
       0,     0,    67,     3,     4,     5,     6,    64,    30,     8,
      68,     0,   201,     0,     0,    33,    34,    35,    36,     0,
       0,    14,     0,     0,     0,    18,    19,     0,     0,     0,
       3,     4,     5,     6,    90,     0,     8,    65,    66,     0,
       0,     0,     0,    67,     0,     0,     0,     0,    14,    30,
       0,    68,    18,    19,     0,     0,    33,    34,    35,    36,
       0,     0,     0,     0,    65,    66,     0,     0,     0,     0,
      67,     3,     4,     5,     6,   155,    30,     8,    68,     0,
       0,     0,     0,    33,    34,    35,    36,     0,     0,    14,
       0,     0,     0,    18,    19,     0,     0,     0,     3,     4,
       5,     6,   179,     0,     8,    65,    66,     0,     0,     0,
       0,    67,     0,     0,     0,     0,    14,    30,     0,    68,
      18,    19,     0,     0,    33,    34,    35,    36,     0,     0,
       0,     0,    65,    66,     0,     0,     0,     0,    67,     0,
       0,     0,     0,     0,    30,     0,    68,     0,     0,     0,
       0,    33,    34,    35,    36,    99,   100,   101,   102,   103,
     104,   105,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   106,     0,     0,     0,     0,     0,     0,     0,     0,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
       0,     0,   150,   120,     0,   121,     0,     0,     0,   122,
       0,     0,     0,     0,     0,     0,   123,    99,   100,   101,
     102,   103,   104,   105,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   106,     0,     0,     0,     0,     0,     0,
       0,     0,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,     0,     0,   150,   120,     0,   121,     0,     0,
       0,   122,   176,    99,   100,   101,   102,   103,   104,   105,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   106,
       0,     0,     0,     0,     0,     0,     0,     0,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,     0,     0,
     150,   120,     0,   121,   172,     0,     0,   122,    99,   100,
     101,   102,   103,   104,   105,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   106,     0,     0,     0,     0,     0,
       0,     0,     0,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,     0,     0,   150,   120,     0,   121,   243,
       0,     0,   122,    99,   100,   101,   102,   103,   104,   105,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   106,
       0,     0,     0,     0,     0,     0,     0,     0,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,   246,     0,
     150,   120,     0,   121,     0,     0,     0,   122,    99,   100,
     101,   102,   103,   104,   105,     0,     0,   289,     0,     0,
       0,     0,     0,     0,   106,     0,     0,     0,     0,     0,
       0,     0,     0,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,     0,     0,   150,   120,     0,   121,     0,
       0,     0,   122,    99,   100,   101,   102,   103,   104,   105,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   106,
       0,     0,     0,     0,     0,     0,     0,     0,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,     0,     0,
     150,   120,     0,   121,   296,     0,     0,   122,    99,   100,
     101,   102,   103,   104,   105,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   106,     0,     0,     0,     0,     0,
       0,     0,     0,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,     0,     0,   150,   120,     0,   121,     0,
       0,     0,   122,   102,   103,   104,   105,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   106,     0,     0,     0,
       0,     0,     0,     0,     0,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,   102,   103,   104,   105,     0,
       0,     0,     0,     0,   122,     0,     0,     0,   106,     0,
       0,     0,     0,     0,     0,     0,     0,   108,   109,   110,
     111,   112,     0,     0,     0,   116,   117,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   122
  };

  const short
  Parser::yycheck_[] =
  {
      32,    22,   126,    46,    96,    97,     9,    19,     7,    10,
       9,    45,    10,    10,     8,    18,     8,     9,    52,    53,
      27,    55,    21,     7,    45,     9,    18,    35,     8,     8,
       8,    52,    53,    76,    55,    53,    35,    21,     8,    38,
       9,    40,    19,    54,    62,    66,    21,    20,    55,    18,
      62,    62,    51,     9,    38,    47,    40,    56,    52,    62,
      59,    62,    18,    20,    62,    62,    58,    47,    47,    52,
      53,    55,    56,    47,    52,    59,     0,   120,   121,    58,
      53,   124,    52,    58,    59,    62,     9,     7,    62,    35,
      46,   125,    52,    35,     0,    18,    53,     3,     4,     5,
       6,     7,    62,     9,   125,    11,    12,    13,    14,    15,
      50,    52,    50,    35,   238,    21,    22,    23,    24,    25,
      26,    62,    62,    46,    62,     7,    35,     9,    46,    47,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    21,
      51,    35,    48,    49,    35,    51,    35,    53,    27,    35,
      56,    57,    58,    59,    60,    52,    38,    52,    40,    38,
      39,    40,   254,   255,    35,    62,    46,    62,    52,   201,
      35,    18,     7,    53,    56,    51,    55,    59,    62,   213,
      11,    12,    13,    14,    15,    16,    17,   221,    52,    52,
      51,    51,   213,    52,    51,     9,    27,    63,    62,    62,
     221,   244,     9,    62,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    52,    47,    48,    49,    52,
      51,    53,     7,     7,    55,    62,   260,     7,    52,    62,
       8,    62,   264,   265,     7,     7,     7,   269,    62,   260,
     274,   273,    46,   275,     7,   277,     7,    62,    51,     3,
     284,    51,     9,   274,    51,   289,    20,   291,    46,    53,
      53,    18,     7,   284,    53,    51,    53,    46,   289,    51,
     291,    28,    29,    30,    31,    32,    33,    34,   312,   311,
      46,    20,   314,   317,   316,    53,    53,   319,    46,    46,
      46,   312,     7,    15,    46,   224,   317,   331,    51,    21,
     262,   333,   334,   335,   336,    27,    53,    53,    30,    31,
     331,    33,    34,    53,   140,    53,    27,    53,   173,   351,
     125,   235,    -1,   231,    46,    36,    37,    38,    39,    40,
      -1,    -1,    -1,    55,    -1,    -1,    58,    59,    60,    61,
      62,    -1,    -1,    65,    55,    67,    68,    -1,    70,    71,
      -1,    -1,    74,    -1,    76,    -1,    -1,    -1,    80,    81,
      82,    83,    84,    -1,    86,    -1,    28,    29,    30,    31,
      32,    -1,    -1,    -1,    -1,    -1,    98,    99,   100,   101,
     102,   103,   104,   105,    46,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,   118,   119,   120,   121,
      -1,   123,   124,    -1,   126,   127,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,     4,     5,     6,     7,    -1,     9,   150,    11,
      12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,    21,
      22,    23,    24,    25,    26,    -1,    -1,    -1,   170,    -1,
      -1,    -1,    -1,    -1,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    48,    49,    -1,    51,
      -1,    53,    54,    -1,    56,    57,    58,    59,    60,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   215,    -1,    -1,    -1,    -1,    -1,    -1,
     222,    -1,    -1,    -1,    -1,    -1,   228,    -1,    -1,    -1,
      -1,   233,    -1,    -1,    -1,    -1,   238,    -1,    -1,    -1,
     242,    -1,   244,    -1,   246,    -1,    -1,    -1,    -1,     3,
       4,     5,     6,     7,    -1,     9,    -1,    11,    12,    13,
      14,    15,    -1,    -1,    -1,    -1,    -1,    21,    22,    23,
      24,    25,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   283,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    48,    49,    -1,    51,    -1,    53,
      54,    -1,    56,    57,    58,    59,    60,     3,     4,     5,
       6,     7,    -1,     9,    -1,    11,    12,    13,    14,    15,
      -1,    -1,    -1,    -1,    -1,    21,    22,    23,    24,    25,
      26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    -1,
      -1,    -1,    48,    49,    -1,    51,    -1,    53,    54,    -1,
      56,    57,    58,    59,    60,     3,     4,     5,     6,     7,
      -1,     9,    -1,    11,    12,    13,    14,    15,    -1,    -1,
      -1,    -1,    -1,    21,    22,    23,    24,    25,    26,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    -1,    -1,    -1,
      48,    49,    -1,    51,    -1,    53,    54,    -1,    56,    57,
      58,    59,    60,     3,     4,     5,     6,     7,    -1,     9,
      -1,    11,    12,    13,    14,    15,    -1,    -1,    -1,    -1,
      -1,    21,    22,    23,    24,    25,    26,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    -1,    -1,    -1,    48,    49,
      -1,    51,    -1,    53,    54,    -1,    56,    57,    58,    59,
      60,     3,     4,     5,     6,     7,    -1,     9,    -1,    11,
      12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,    21,
      22,    23,    24,    25,    26,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    48,    49,    -1,    51,
      -1,    53,    54,    -1,    56,    57,    58,    59,    60,     3,
       4,     5,     6,     7,    -1,     9,    -1,    11,    12,    13,
      14,    15,    -1,    -1,    -1,    -1,    -1,    21,    22,    23,
      24,    25,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    48,    49,    -1,    51,    -1,    53,
      54,    -1,    56,    57,    58,    59,    60,     3,     4,     5,
       6,     7,    -1,     9,    -1,    11,    12,    13,    14,    15,
      -1,    -1,    -1,    -1,    -1,    21,    22,    23,    24,    25,
      26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    -1,
      -1,    -1,    48,    49,    -1,    51,    -1,    53,    54,    -1,
      56,    57,    58,    59,    60,     3,     4,     5,     6,     7,
      -1,     9,    -1,    11,    12,    13,    14,    15,    -1,    -1,
      -1,    -1,    -1,    21,    22,    23,    24,    25,    26,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    -1,    -1,    -1,
      48,    49,    -1,    51,    -1,    53,    54,    -1,    56,    57,
      58,    59,    60,     3,     4,     5,     6,     7,    -1,     9,
      -1,    11,    12,    13,    14,    15,    -1,    -1,    -1,    -1,
      -1,    21,    22,    23,    24,    25,    26,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    -1,    -1,    -1,    48,    49,
      -1,    51,    -1,    53,    54,    -1,    56,    57,    58,    59,
      60,     3,     4,     5,     6,     7,    -1,     9,    -1,    11,
      12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,    21,
      22,    23,    24,    25,    26,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    48,    49,    -1,    51,
      -1,    53,    54,    -1,    56,    57,    58,    59,    60,     3,
       4,     5,     6,     7,    -1,     9,    -1,    11,    12,    13,
      14,    15,    -1,    -1,    -1,    -1,    -1,    21,    22,    23,
      24,    25,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    48,    49,    -1,    51,    -1,    53,
      54,    -1,    56,    57,    58,    59,    60,     3,     4,     5,
       6,     7,    -1,     9,    -1,    11,    12,    13,    14,    15,
      -1,    -1,    -1,    -1,    -1,    21,    22,    23,    24,    25,
      26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    -1,
      -1,    -1,    48,    49,    -1,    51,    -1,    53,    54,    -1,
      56,    57,    58,    59,    60,     3,     4,     5,     6,     7,
      -1,     9,    -1,    11,    12,    13,    14,    15,    -1,    -1,
      -1,    -1,    -1,    21,    22,    23,    24,    25,    26,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    -1,    -1,    -1,
      48,    49,    -1,    51,    -1,    53,    54,    -1,    56,    57,
      58,    59,    60,     3,     4,     5,     6,     7,    -1,     9,
      -1,    11,    12,    13,    14,    15,    -1,    -1,    -1,    -1,
      -1,    21,    22,    23,    24,    25,    26,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    -1,    -1,    -1,    48,    49,
      -1,    51,    -1,    53,    54,    -1,    56,    57,    58,    59,
      60,     3,     4,     5,     6,     7,    -1,     9,    -1,    11,
      12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,    21,
      22,    23,    24,    25,    26,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    48,    49,    -1,    51,
      -1,    53,    54,    -1,    56,    57,    58,    59,    60,     3,
       4,     5,     6,     7,    -1,     9,    -1,    11,    12,    13,
      14,    15,    -1,    -1,    -1,    -1,    -1,    21,    22,    23,
      24,    25,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    48,    49,    -1,    51,    -1,    53,
      54,    -1,    56,    57,    58,    59,    60,     3,     4,     5,
       6,     7,    -1,     9,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    21,    -1,    -1,    -1,    25,
      26,    -1,    -1,    -1,     3,     4,     5,     6,     7,    35,
       9,    37,    38,    -1,    -1,    -1,    -1,    43,    -1,    -1,
      -1,    -1,    21,    49,    -1,    51,    25,    26,    -1,    -1,
      56,    57,    58,    59,    -1,    -1,    35,    -1,    37,    38,
      -1,    -1,    -1,    -1,    43,     3,     4,     5,     6,     7,
      49,     9,    51,    -1,    -1,    -1,    -1,    56,    57,    58,
      59,    -1,    -1,    21,    -1,    -1,    -1,    25,    26,    -1,
      -1,    -1,     3,     4,     5,     6,     7,    -1,     9,    37,
      38,    -1,    40,    -1,    -1,    43,    -1,    -1,    -1,    -1,
      21,    49,    -1,    51,    25,    26,    -1,    -1,    56,    57,
      58,    59,    -1,    -1,    -1,    -1,    37,    38,    -1,    -1,
      -1,    -1,    43,     3,     4,     5,     6,     7,    49,     9,
      51,    -1,    53,    -1,    -1,    56,    57,    58,    59,    -1,
      -1,    21,    -1,    -1,    -1,    25,    26,    -1,    -1,    -1,
       3,     4,     5,     6,     7,    -1,     9,    37,    38,    -1,
      -1,    -1,    -1,    43,    -1,    -1,    -1,    -1,    21,    49,
      -1,    51,    25,    26,    -1,    -1,    56,    57,    58,    59,
      -1,    -1,    -1,    -1,    37,    38,    -1,    -1,    -1,    -1,
      43,     3,     4,     5,     6,     7,    49,     9,    51,    -1,
      -1,    -1,    -1,    56,    57,    58,    59,    -1,    -1,    21,
      -1,    -1,    -1,    25,    26,    -1,    -1,    -1,     3,     4,
       5,     6,     7,    -1,     9,    37,    38,    -1,    -1,    -1,
      -1,    43,    -1,    -1,    -1,    -1,    21,    49,    -1,    51,
      25,    26,    -1,    -1,    56,    57,    58,    59,    -1,    -1,
      -1,    -1,    37,    38,    -1,    -1,    -1,    -1,    43,    -1,
      -1,    -1,    -1,    -1,    49,    -1,    51,    -1,    -1,    -1,
      -1,    56,    57,    58,    59,    11,    12,    13,    14,    15,
      16,    17,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      -1,    -1,    48,    49,    -1,    51,    -1,    -1,    -1,    55,
      -1,    -1,    -1,    -1,    -1,    -1,    62,    11,    12,    13,
      14,    15,    16,    17,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    27,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    45,    -1,    -1,    48,    49,    -1,    51,    -1,    -1,
      -1,    55,    56,    11,    12,    13,    14,    15,    16,    17,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    -1,
      48,    49,    -1,    51,    52,    -1,    -1,    55,    11,    12,
      13,    14,    15,    16,    17,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    48,    49,    -1,    51,    52,
      -1,    -1,    55,    11,    12,    13,    14,    15,    16,    17,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    46,    -1,
      48,    49,    -1,    51,    -1,    -1,    -1,    55,    11,    12,
      13,    14,    15,    16,    17,    -1,    -1,    20,    -1,    -1,
      -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    48,    49,    -1,    51,    -1,
      -1,    -1,    55,    11,    12,    13,    14,    15,    16,    17,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    -1,
      48,    49,    -1,    51,    52,    -1,    -1,    55,    11,    12,
      13,    14,    15,    16,    17,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    48,    49,    -1,    51,    -1,
      -1,    -1,    55,    14,    15,    16,    17,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    45,    14,    15,    16,    17,    -1,
      -1,    -1,    -1,    -1,    55,    -1,    -1,    -1,    27,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    44,    45,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    55
  };

  const signed char
  Parser::yystos_[] =
  {
       0,    89,    90,     3,     4,     5,     6,     7,     9,    11,
      12,    13,    14,    15,    21,    22,    23,    24,    25,    26,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    48,
      49,    51,    53,    56,    57,    58,    59,    60,    67,    73,
      77,    80,    86,    88,     0,     9,    18,    28,    29,    30,
      31,    32,    33,    34,    46,    81,     7,    78,    35,    35,
      35,    35,    35,    51,     7,    37,    38,    43,    51,    67,
      35,    35,    67,     7,    35,    40,    51,    71,    72,    73,
      35,    35,    35,    35,    35,    67,    35,    51,    67,    70,
       7,    67,    87,    89,    67,    67,    51,    51,    51,    11,
      12,    13,    14,    15,    16,    17,    27,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    47,    48,
      49,    51,    55,    62,    18,     9,    47,    62,    63,    71,
      79,    70,    71,    80,    71,    80,     7,    67,    71,    73,
      10,    62,    67,    67,    67,    67,    67,     7,    68,    69,
      48,    67,    67,    67,    53,     7,    70,    84,    85,     8,
      67,    67,    67,    67,    67,    67,     7,    82,    83,    50,
      62,    62,    52,    52,    62,    54,    56,    69,    69,     7,
      67,    67,    67,    67,    67,    67,    67,    67,     7,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      67,    53,    67,    70,    70,     7,    67,    70,    79,    67,
      86,    67,    10,    62,    19,    47,    58,    21,    58,    77,
       7,    46,    47,    52,    62,     7,    75,    76,    46,    52,
      52,    62,     7,    46,    52,    62,    67,     7,    81,     7,
      52,    52,    46,    52,    51,    89,    46,    50,    52,    19,
      10,    71,    67,     3,    51,    51,    71,    67,    20,    68,
      46,    54,    62,    67,    53,    53,     7,    84,    67,    53,
      82,    86,    20,    53,    46,    53,    67,    53,    70,    54,
      67,    69,    69,    47,    51,    71,    75,    89,    89,    20,
      89,    51,    89,    71,    74,    89,    52,    89,    52,    46,
      52,    52,    67,    71,    54,    54,    55,    71,    54,    71,
      54,    53,    62,    54,    53,    54,    53,    20,    20,    53,
      52,    46,    46,     7,    46,    52,    89,    71,    89,    89,
      71,    51,    89,    53,    53,    53,    53,    54,    54,    54,
      71,    54,    89,    89,    89,    89,    52,    54,    54,    54,
      54,    53,    89,    54
  };

  const signed char
  Parser::yyr1_[] =
  {
       0,    66,    67,    67,    67,    67,    67,    67,    67,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      68,    68,    68,    68,    69,    69,    69,    70,    70,    70,
      71,    71,    72,    72,    72,    73,    73,    73,    73,    73,
      73,    73,    74,    74,    75,    75,    76,    76,    77,    77,
      78,    78,    79,    79,    80,    80,    80,    80,    80,    81,
      81,    81,    81,    81,    81,    82,    82,    83,    83,    84,
      85,    85,    86,    86,    87,    87,    88,    88,    88,    88,
      88,    88,    88,    88,    88,    88,    88,    88,    88,    88,
      88,    88,    88,    88,    88,    88,    88,    88,    88,    88,
      88,    88,    88,    88,    88,    88,    88,    88,    88,    88,
      88,    88,    88,    88,    88,    88,    88,    88,    89,    89,
      90
  };

  const signed char
  Parser::yyr2_[] =
  {
       0,     2,     1,     1,     1,     1,     1,     1,     1,     3,
       3,     3,     3,     3,     3,     3,     3,     5,     3,     3,
       3,     3,     3,     3,     2,     2,     3,     3,     3,     3,
       3,     6,     4,     4,     3,     4,     4,     7,    11,     2,
       1,     3,     3,     5,     0,     1,     3,     0,     1,     3,
       1,     3,     1,     1,     4,     3,     4,     4,     4,     8,
       2,     1,     1,     3,     3,     1,     1,     3,     7,     9,
       1,     3,     1,     3,     7,     9,     4,    10,    14,     1,
       1,     1,     1,     1,     1,     5,     6,     1,     3,     3,
       1,     3,     3,     3,     3,     3,     0,     2,     1,     1,
       1,     1,     3,     3,     3,     3,     5,     5,     5,     3,
       3,     3,     3,     3,     5,     9,     7,     9,     7,     7,
      11,    11,     7,    11,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     0,     3,
       1
  };




#if YYDEBUG
  const unsigned char
  Parser::yyrline_[] =
  {
       0,    87,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     126,   127,   128,   129,   132,   135,   136,   138,   139,   140,
     142,   143,   145,   146,   147,   149,   150,   151,   152,   153,
     154,   155,   157,   158,   161,   162,   164,   165,   167,   168,
     170,   171,   173,   174,   177,   178,   179,   180,   181,   183,
     184,   185,   186,   187,   188,   190,   191,   193,   194,   197,
     199,   200,   202,   203,   205,   206,   208,   209,   210,   211,
     212,   213,   214,   215,   216,   217,   218,   219,   220,   221,
     222,   223,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   241,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     253
  };

  void
  Parser::yy_stack_print_ () const
  {
    *yycdebug_ << "Stack now";
    for (stack_type::const_iterator
           i = yystack_.begin (),
           i_end = yystack_.end ();
         i != i_end; ++i)
      *yycdebug_ << ' ' << int (i->state);
    *yycdebug_ << '\n';
  }

  void
  Parser::yy_reduce_print_ (int yyrule) const
  {
    int yylno = yyrline_[yyrule];
    int yynrhs = yyr2_[yyrule];
    // Print the symbols being reduced, and their result.
    *yycdebug_ << "Reducing stack by rule " << yyrule - 1
               << " (line " << yylno << "):\n";
    // The symbols being reduced.
    for (int yyi = 0; yyi < yynrhs; yyi++)
      YY_SYMBOL_PRINT ("   $" << yyi + 1 << " =",
                       yystack_[(yynrhs) - (yyi + 1)]);
  }
#endif // YYDEBUG

  Parser::symbol_kind_type
  Parser::yytranslate_ (int t) YY_NOEXCEPT
  {
    // YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to
    // TOKEN-NUM as returned by yylex.
    static
    const signed char
    translate_table[] =
    {
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    57,     2,    59,    60,    40,    43,     2,
      51,    52,    38,    36,    62,    37,    55,    39,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    46,    63,
      44,    47,    45,    48,    58,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    49,     2,    50,    41,     2,    56,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    53,    42,    54,    61,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    64,    65
    };
    // Last valid token kind.
    const int code_max = 292;

    if (t <= 0)
      return symbol_kind::S_YYEOF;
    else if (t <= code_max)
      return static_cast <symbol_kind_type> (translate_table[t]);
    else
      return symbol_kind::S_YYUNDEF;
  }

#line 6 "src/syntax.ast.y"
} // parser
#line 3135 "src/generated/ast_parser.cpp"

#line 254 "src/syntax.ast.y"

