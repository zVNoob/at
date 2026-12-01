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
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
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
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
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
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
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
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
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
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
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
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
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
      case symbol_kind::S_class: // class
      case symbol_kind::S_template_arg_declare_list: // template_arg_declare_list
      case symbol_kind::S_template_arg_list: // template_arg_list
      case symbol_kind::S_anonymous_template: // anonymous_template
      case symbol_kind::S_declare: // declare
      case symbol_kind::S_cast_stmt: // cast_stmt
      case symbol_kind::S_cast_stmt_list: // cast_stmt_list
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
#line 83 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1213 "src/generated/ast_parser.cpp"
    break;

  case 3: // expr: "@$"
#line 84 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1219 "src/generated/ast_parser.cpp"
    break;

  case 4: // expr: "#$"
#line 85 "src/syntax.ast.y"
                 { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1225 "src/generated/ast_parser.cpp"
    break;

  case 5: // expr: DECIMAL
#line 86 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1231 "src/generated/ast_parser.cpp"
    break;

  case 6: // expr: STRING
#line 87 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1237 "src/generated/ast_parser.cpp"
    break;

  case 7: // expr: IDENTIFIER
#line 88 "src/syntax.ast.y"
                 { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1243 "src/generated/ast_parser.cpp"
    break;

  case 8: // expr: IMPORT
#line 89 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1249 "src/generated/ast_parser.cpp"
    break;

  case 9: // expr: expr '+' expr
#line 90 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1255 "src/generated/ast_parser.cpp"
    break;

  case 10: // expr: expr '-' expr
#line 91 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1261 "src/generated/ast_parser.cpp"
    break;

  case 11: // expr: expr '*' expr
#line 92 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1267 "src/generated/ast_parser.cpp"
    break;

  case 12: // expr: expr '/' expr
#line 93 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1273 "src/generated/ast_parser.cpp"
    break;

  case 13: // expr: expr '%' expr
#line 94 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1279 "src/generated/ast_parser.cpp"
    break;

  case 14: // expr: expr '^' expr
#line 95 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1285 "src/generated/ast_parser.cpp"
    break;

  case 15: // expr: expr '|' expr
#line 96 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1291 "src/generated/ast_parser.cpp"
    break;

  case 16: // expr: expr '&' expr
#line 97 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1297 "src/generated/ast_parser.cpp"
    break;

  case 17: // expr: expr '?' expr ':' expr
#line 98 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1303 "src/generated/ast_parser.cpp"
    break;

  case 18: // expr: expr '<' expr
#line 99 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1309 "src/generated/ast_parser.cpp"
    break;

  case 19: // expr: expr '>' expr
#line 100 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1315 "src/generated/ast_parser.cpp"
    break;

  case 20: // expr: expr "<=" expr
#line 101 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1321 "src/generated/ast_parser.cpp"
    break;

  case 21: // expr: expr ">=" expr
#line 102 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1327 "src/generated/ast_parser.cpp"
    break;

  case 22: // expr: expr "==" expr
#line 103 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1333 "src/generated/ast_parser.cpp"
    break;

  case 23: // expr: expr "!=" expr
#line 104 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1339 "src/generated/ast_parser.cpp"
    break;

  case 24: // expr: '-' expr
#line 105 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1345 "src/generated/ast_parser.cpp"
    break;

  case 25: // expr: '!' expr
#line 106 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1351 "src/generated/ast_parser.cpp"
    break;

  case 26: // expr: expr "||" expr
#line 107 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1357 "src/generated/ast_parser.cpp"
    break;

  case 27: // expr: expr "&&" expr
#line 108 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1363 "src/generated/ast_parser.cpp"
    break;

  case 28: // expr: expr "^^" expr
#line 109 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1369 "src/generated/ast_parser.cpp"
    break;

  case 29: // expr: '(' expr ')'
#line 110 "src/syntax.ast.y"
                   { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1375 "src/generated/ast_parser.cpp"
    break;

  case 30: // expr: expr '.' IDENTIFIER
#line 111 "src/syntax.ast.y"
                          { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1381 "src/generated/ast_parser.cpp"
    break;

  case 31: // expr: expr ".$" IDENTIFIER '(' expr_list ')'
#line 112 "src/syntax.ast.y"
                                             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1387 "src/generated/ast_parser.cpp"
    break;

  case 32: // expr: expr '(' expr_list ')'
#line 113 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1393 "src/generated/ast_parser.cpp"
    break;

  case 33: // expr: expr '[' expr_list ']'
#line 114 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1399 "src/generated/ast_parser.cpp"
    break;

  case 34: // expr: '[' expr_list ']'
#line 115 "src/syntax.ast.y"
                        { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1405 "src/generated/ast_parser.cpp"
    break;

  case 35: // expr: IDENTIFIER "<{" expr_list "}>"
#line 116 "src/syntax.ast.y"
                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1411 "src/generated/ast_parser.cpp"
    break;

  case 36: // expr: complex_type "<{" expr_list "}>"
#line 117 "src/syntax.ast.y"
                                       { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1417 "src/generated/ast_parser.cpp"
    break;

  case 37: // expr: '@' '(' func_arg_declare_list ')' '{' scope '}'
#line 118 "src/syntax.ast.y"
                                                      { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1423 "src/generated/ast_parser.cpp"
    break;

  case 38: // expr: '@' '(' func_arg_declare_list ')' "->" '(' type ')' '{' scope '}'
#line 119 "src/syntax.ast.y"
                                                                        { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[10].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[10].value.as < at::AstPtr > ()); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1429 "src/generated/ast_parser.cpp"
    break;

  case 39: // expr: '&' expr
#line 120 "src/syntax.ast.y"
               { yylhs.value.as < at::AstPtr > () = at::makeNode("expr", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1435 "src/generated/ast_parser.cpp"
    break;

  case 40: // func_arg_declare: IDENTIFIER
#line 122 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1441 "src/generated/ast_parser.cpp"
    break;

  case 41: // func_arg_declare: IDENTIFIER '=' expr
#line 123 "src/syntax.ast.y"
                                      { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1447 "src/generated/ast_parser.cpp"
    break;

  case 42: // func_arg_declare: IDENTIFIER ':' type
#line 124 "src/syntax.ast.y"
                                      { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1453 "src/generated/ast_parser.cpp"
    break;

  case 43: // func_arg_declare: IDENTIFIER ':' type '=' expr
#line 125 "src/syntax.ast.y"
                                               { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1459 "src/generated/ast_parser.cpp"
    break;

  case 44: // func_arg_declare_list: %empty
#line 128 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare_list_empty", "", {yylhs.location.begin.line, yylhs.location.begin.column}); }
#line 1465 "src/generated/ast_parser.cpp"
    break;

  case 45: // func_arg_declare_list: func_arg_declare
#line 131 "src/syntax.ast.y"
                                        { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1471 "src/generated/ast_parser.cpp"
    break;

  case 46: // func_arg_declare_list: func_arg_declare_list ',' func_arg_declare
#line 132 "src/syntax.ast.y"
                                                                  { yylhs.value.as < at::AstPtr > () = at::makeNode("func_arg_declare_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1477 "src/generated/ast_parser.cpp"
    break;

  case 47: // expr_list: %empty
#line 134 "src/syntax.ast.y"
                  { yylhs.value.as < at::AstPtr > () = at::makeNode("expr_list_empty", "", {yylhs.location.begin.line, yylhs.location.begin.column}); }
#line 1483 "src/generated/ast_parser.cpp"
    break;

  case 48: // expr_list: expr
#line 135 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("expr_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1489 "src/generated/ast_parser.cpp"
    break;

  case 49: // expr_list: expr_list ',' expr
#line 136 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("expr_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1495 "src/generated/ast_parser.cpp"
    break;

  case 50: // type: base_type
#line 138 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1501 "src/generated/ast_parser.cpp"
    break;

  case 51: // type: type "::" IDENTIFIER
#line 139 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1507 "src/generated/ast_parser.cpp"
    break;

  case 52: // base_type: IDENTIFIER
#line 141 "src/syntax.ast.y"
                                        { yylhs.value.as < at::AstPtr > () = at::makeNode("base_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1513 "src/generated/ast_parser.cpp"
    break;

  case 53: // base_type: complex_type
#line 142 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("base_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1519 "src/generated/ast_parser.cpp"
    break;

  case 54: // complex_type: '`' expr '`'
#line 144 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1525 "src/generated/ast_parser.cpp"
    break;

  case 55: // complex_type: IDENTIFIER "<|" template_arg_list "|>"
#line 145 "src/syntax.ast.y"
                                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1531 "src/generated/ast_parser.cpp"
    break;

  case 56: // complex_type: anonymous_template "<|" template_arg_list "|>"
#line 146 "src/syntax.ast.y"
                                                             { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1537 "src/generated/ast_parser.cpp"
    break;

  case 57: // complex_type: "@?" '(' func_arg_declare_list ')'
#line 147 "src/syntax.ast.y"
                                                 { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1543 "src/generated/ast_parser.cpp"
    break;

  case 58: // complex_type: "@?" '(' func_arg_declare_list ')' "->" '(' type ')'
#line 148 "src/syntax.ast.y"
                                                                   { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1549 "src/generated/ast_parser.cpp"
    break;

  case 59: // complex_type: '*' type
#line 149 "src/syntax.ast.y"
                       { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1555 "src/generated/ast_parser.cpp"
    break;

  case 60: // complex_type: class
#line 150 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("complex_type", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1561 "src/generated/ast_parser.cpp"
    break;

  case 61: // type_list: type
#line 152 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("type_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1567 "src/generated/ast_parser.cpp"
    break;

  case 62: // type_list: type_list ',' type
#line 153 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("type_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1573 "src/generated/ast_parser.cpp"
    break;

  case 63: // class: '#' '(' func_arg_declare_list ')' '{' scope '}'
#line 155 "src/syntax.ast.y"
                                                       { yylhs.value.as < at::AstPtr > () = at::makeNode("class", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1579 "src/generated/ast_parser.cpp"
    break;

  case 64: // class: '#' '(' func_arg_declare_list ')' ':' type_list '{' scope '}'
#line 156 "src/syntax.ast.y"
                                                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("class", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1585 "src/generated/ast_parser.cpp"
    break;

  case 65: // template_arg_declare_list: IDENTIFIER
#line 158 "src/syntax.ast.y"
                                      { yylhs.value.as < at::AstPtr > () = at::makeNode("template_arg_declare_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1591 "src/generated/ast_parser.cpp"
    break;

  case 66: // template_arg_declare_list: template_arg_declare_list ',' IDENTIFIER
#line 159 "src/syntax.ast.y"
                                                                    { yylhs.value.as < at::AstPtr > () = at::makeNode("template_arg_declare_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1597 "src/generated/ast_parser.cpp"
    break;

  case 67: // template_arg_list: type
#line 161 "src/syntax.ast.y"
                        { yylhs.value.as < at::AstPtr > () = at::makeNode("template_arg_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1603 "src/generated/ast_parser.cpp"
    break;

  case 68: // template_arg_list: template_arg_list ',' type
#line 162 "src/syntax.ast.y"
                                              { yylhs.value.as < at::AstPtr > () = at::makeNode("template_arg_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1609 "src/generated/ast_parser.cpp"
    break;

  case 69: // anonymous_template: "<|" template_arg_declare_list "|>" "@?" '(' func_arg_declare_list ')'
#line 165 "src/syntax.ast.y"
                                                                                           { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1615 "src/generated/ast_parser.cpp"
    break;

  case 70: // anonymous_template: "<|" template_arg_declare_list "|>" "@?" '(' func_arg_declare_list ')' "->" type
#line 166 "src/syntax.ast.y"
                                                                                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1621 "src/generated/ast_parser.cpp"
    break;

  case 71: // anonymous_template: "<|" template_arg_declare_list "|>" class
#line 167 "src/syntax.ast.y"
                                                              { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1627 "src/generated/ast_parser.cpp"
    break;

  case 72: // anonymous_template: "<|" template_arg_declare_list "|>" '@' '(' func_arg_declare_list ')' '{' scope '}'
#line 168 "src/syntax.ast.y"
                                                                                                        { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1633 "src/generated/ast_parser.cpp"
    break;

  case 73: // anonymous_template: "<|" template_arg_declare_list "|>" '@' '(' func_arg_declare_list ')' "->" '(' type ')' '{' scope '}'
#line 169 "src/syntax.ast.y"
                                                                                                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("anonymous_template", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[13].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[13].value.as < at::AstPtr > ()); if (yystack_[12].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[12].value.as < at::AstPtr > ()); if (yystack_[11].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[11].value.as < at::AstPtr > ()); if (yystack_[10].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[10].value.as < at::AstPtr > ()); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1639 "src/generated/ast_parser.cpp"
    break;

  case 74: // declare: ':'
#line 171 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1645 "src/generated/ast_parser.cpp"
    break;

  case 75: // declare: "^:"
#line 172 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1651 "src/generated/ast_parser.cpp"
    break;

  case 76: // declare: "~:"
#line 173 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1657 "src/generated/ast_parser.cpp"
    break;

  case 77: // declare: "!:"
#line 174 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1663 "src/generated/ast_parser.cpp"
    break;

  case 78: // declare: "!^:"
#line 175 "src/syntax.ast.y"
               { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1669 "src/generated/ast_parser.cpp"
    break;

  case 79: // declare: "!~:"
#line 176 "src/syntax.ast.y"
               { yylhs.value.as < at::AstPtr > () = at::makeNode("declare", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1675 "src/generated/ast_parser.cpp"
    break;

  case 80: // cast_stmt: expr "->" type
#line 178 "src/syntax.ast.y"
                          { yylhs.value.as < at::AstPtr > () = at::makeNode("cast_stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1681 "src/generated/ast_parser.cpp"
    break;

  case 81: // cast_stmt: IDENTIFIER ':' expr "->" type
#line 179 "src/syntax.ast.y"
                                         { yylhs.value.as < at::AstPtr > () = at::makeNode("cast_stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1687 "src/generated/ast_parser.cpp"
    break;

  case 82: // cast_stmt_list: cast_stmt
#line 181 "src/syntax.ast.y"
                          { yylhs.value.as < at::AstPtr > () = at::makeNode("cast_stmt_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1693 "src/generated/ast_parser.cpp"
    break;

  case 83: // cast_stmt_list: cast_stmt_list ',' cast_stmt
#line 182 "src/syntax.ast.y"
                                             { yylhs.value.as < at::AstPtr > () = at::makeNode("cast_stmt_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1699 "src/generated/ast_parser.cpp"
    break;

  case 84: // tuple: expr ',' expr
#line 186 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("tuple", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1705 "src/generated/ast_parser.cpp"
    break;

  case 85: // tuple: tuple ',' expr
#line 187 "src/syntax.ast.y"
                      { yylhs.value.as < at::AstPtr > () = at::makeNode("tuple", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1711 "src/generated/ast_parser.cpp"
    break;

  case 86: // id_tuple_list: IDENTIFIER ',' IDENTIFIER
#line 189 "src/syntax.ast.y"
                                         { yylhs.value.as < at::AstPtr > () = at::makeNode("id_tuple_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1717 "src/generated/ast_parser.cpp"
    break;

  case 87: // id_tuple_list: id_tuple_list ',' IDENTIFIER
#line 190 "src/syntax.ast.y"
                                            { yylhs.value.as < at::AstPtr > () = at::makeNode("id_tuple_list", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1723 "src/generated/ast_parser.cpp"
    break;

  case 88: // stmt: %empty
#line 192 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt_empty", "", {yylhs.location.begin.line, yylhs.location.begin.column}); }
#line 1729 "src/generated/ast_parser.cpp"
    break;

  case 89: // stmt: "@<" expr
#line 193 "src/syntax.ast.y"
                { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1735 "src/generated/ast_parser.cpp"
    break;

  case 90: // stmt: "@<"
#line 194 "src/syntax.ast.y"
           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1741 "src/generated/ast_parser.cpp"
    break;

  case 91: // stmt: "$^"
#line 195 "src/syntax.ast.y"
           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1747 "src/generated/ast_parser.cpp"
    break;

  case 92: // stmt: "$!"
#line 196 "src/syntax.ast.y"
           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1753 "src/generated/ast_parser.cpp"
    break;

  case 93: // stmt: expr
#line 197 "src/syntax.ast.y"
           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1759 "src/generated/ast_parser.cpp"
    break;

  case 94: // stmt: expr '=' expr
#line 198 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1765 "src/generated/ast_parser.cpp"
    break;

  case 95: // stmt: expr "^=" expr
#line 199 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1771 "src/generated/ast_parser.cpp"
    break;

  case 96: // stmt: tuple '=' tuple
#line 200 "src/syntax.ast.y"
                      { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1777 "src/generated/ast_parser.cpp"
    break;

  case 97: // stmt: IDENTIFIER declare expr
#line 201 "src/syntax.ast.y"
                              { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1783 "src/generated/ast_parser.cpp"
    break;

  case 98: // stmt: '(' id_tuple_list ')' declare tuple
#line 202 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1789 "src/generated/ast_parser.cpp"
    break;

  case 99: // stmt: IDENTIFIER declare type '=' expr
#line 203 "src/syntax.ast.y"
                                       { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1795 "src/generated/ast_parser.cpp"
    break;

  case 100: // stmt: IDENTIFIER declare type '@' INTEGER
#line 204 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1801 "src/generated/ast_parser.cpp"
    break;

  case 101: // stmt: IDENTIFIER ":=" type
#line 205 "src/syntax.ast.y"
                           { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1807 "src/generated/ast_parser.cpp"
    break;

  case 102: // stmt: IDENTIFIER "!:=" type
#line 206 "src/syntax.ast.y"
                            { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1813 "src/generated/ast_parser.cpp"
    break;

  case 103: // stmt: IDENTIFIER ":=" anonymous_template
#line 207 "src/syntax.ast.y"
                                         { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1819 "src/generated/ast_parser.cpp"
    break;

  case 104: // stmt: IDENTIFIER "!:=" anonymous_template
#line 208 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1825 "src/generated/ast_parser.cpp"
    break;

  case 105: // stmt: '{' scope '}'
#line 209 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1831 "src/generated/ast_parser.cpp"
    break;

  case 106: // stmt: expr '?' '{' scope '}'
#line 210 "src/syntax.ast.y"
                             { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1837 "src/generated/ast_parser.cpp"
    break;

  case 107: // stmt: expr '?' '{' scope '}' ':' '{' scope '}'
#line 211 "src/syntax.ast.y"
                                               { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1843 "src/generated/ast_parser.cpp"
    break;

  case 108: // stmt: '$' '(' expr ')' '{' scope '}'
#line 212 "src/syntax.ast.y"
                                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1849 "src/generated/ast_parser.cpp"
    break;

  case 109: // stmt: '$' '(' IDENTIFIER ':' expr ')' '{' scope '}'
#line 213 "src/syntax.ast.y"
                                                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1855 "src/generated/ast_parser.cpp"
    break;

  case 110: // stmt: '*' '(' expr_list ')' '{' scope '}'
#line 214 "src/syntax.ast.y"
                                          { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1861 "src/generated/ast_parser.cpp"
    break;

  case 111: // stmt: '*' '(' expr_list ')' '{' scope '}' ':' '{' scope '}'
#line 215 "src/syntax.ast.y"
                                                            { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[10].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[10].value.as < at::AstPtr > ()); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1867 "src/generated/ast_parser.cpp"
    break;

  case 112: // stmt: '?' '(' cast_stmt_list ')' '{' scope '}'
#line 216 "src/syntax.ast.y"
                                               { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1873 "src/generated/ast_parser.cpp"
    break;

  case 113: // stmt: '?' '(' cast_stmt_list ')' '{' scope '}' ':' '{' scope '}'
#line 217 "src/syntax.ast.y"
                                                                 { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[10].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[10].value.as < at::AstPtr > ()); if (yystack_[9].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[9].value.as < at::AstPtr > ()); if (yystack_[8].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[8].value.as < at::AstPtr > ()); if (yystack_[7].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[7].value.as < at::AstPtr > ()); if (yystack_[6].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[6].value.as < at::AstPtr > ()); if (yystack_[5].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[5].value.as < at::AstPtr > ()); if (yystack_[4].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[4].value.as < at::AstPtr > ()); if (yystack_[3].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[3].value.as < at::AstPtr > ()); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1879 "src/generated/ast_parser.cpp"
    break;

  case 114: // stmt: '+' "^=" expr
#line 218 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1885 "src/generated/ast_parser.cpp"
    break;

  case 115: // stmt: '-' "^=" expr
#line 219 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1891 "src/generated/ast_parser.cpp"
    break;

  case 116: // stmt: '*' "^=" expr
#line 220 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1897 "src/generated/ast_parser.cpp"
    break;

  case 117: // stmt: '/' "^=" expr
#line 221 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1903 "src/generated/ast_parser.cpp"
    break;

  case 118: // stmt: '%' "^=" expr
#line 222 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1909 "src/generated/ast_parser.cpp"
    break;

  case 119: // stmt: '^' "^=" expr
#line 223 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1915 "src/generated/ast_parser.cpp"
    break;

  case 120: // stmt: '&' "^=" expr
#line 224 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1921 "src/generated/ast_parser.cpp"
    break;

  case 121: // stmt: '|' "^=" expr
#line 225 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1927 "src/generated/ast_parser.cpp"
    break;

  case 122: // stmt: "||" "^=" expr
#line 226 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1933 "src/generated/ast_parser.cpp"
    break;

  case 123: // stmt: "&&" "^=" expr
#line 227 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1939 "src/generated/ast_parser.cpp"
    break;

  case 124: // stmt: "^^" "^=" expr
#line 228 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1945 "src/generated/ast_parser.cpp"
    break;

  case 125: // stmt: "==" "^=" expr
#line 229 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1951 "src/generated/ast_parser.cpp"
    break;

  case 126: // stmt: "<=" "^=" expr
#line 230 "src/syntax.ast.y"
                     { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1957 "src/generated/ast_parser.cpp"
    break;

  case 127: // stmt: '<' "^=" expr
#line 231 "src/syntax.ast.y"
                    { yylhs.value.as < at::AstPtr > () = at::makeNode("stmt", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1963 "src/generated/ast_parser.cpp"
    break;

  case 128: // scope: %empty
#line 232 "src/syntax.ast.y"
              { yylhs.value.as < at::AstPtr > () = at::makeNode("scope_empty", "", {yylhs.location.begin.line, yylhs.location.begin.column}); }
#line 1969 "src/generated/ast_parser.cpp"
    break;

  case 129: // scope: scope stmt ';'
#line 233 "src/syntax.ast.y"
                      { yylhs.value.as < at::AstPtr > () = at::makeNode("scope", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[2].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[2].value.as < at::AstPtr > ()); if (yystack_[1].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[1].value.as < at::AstPtr > ()); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); }
#line 1975 "src/generated/ast_parser.cpp"
    break;

  case 130: // start: scope
#line 235 "src/syntax.ast.y"
             { yylhs.value.as < at::AstPtr > () = at::makeNode("start", "", {yylhs.location.begin.line, yylhs.location.begin.column}); if (yystack_[0].value.as < at::AstPtr > ()) yylhs.value.as < at::AstPtr > ()->children.push_back(yystack_[0].value.as < at::AstPtr > ()); at::g_parse_result = yylhs.value.as < at::AstPtr > (); }
#line 1981 "src/generated/ast_parser.cpp"
    break;


#line 1985 "src/generated/ast_parser.cpp"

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
        std::string msg = YY_("syntax error");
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

#if YYDEBUG || 0
  const char *
  Parser::symbol_name (symbol_kind_type yysymbol)
  {
    return yytname_[yysymbol];
  }
#endif // #if YYDEBUG || 0









  const signed char Parser::yypact_ninf_ = -121;

  const short Parser::yytable_ninf_ = -131;

  const short
  Parser::yypact_[] =
  {
    -121,   120,    26,  -121,  -121,  -121,  -121,   177,    23,    -7,
      72,   101,   113,   132,   119,  1377,  -121,  -121,  -121,  -121,
     137,    37,     1,   152,   154,   178,   181,  1309,   182,   134,
    1377,  1404,  -121,  1377,  1377,   170,   180,   183,  1562,   214,
    -121,   224,    50,   173,  -121,    28,  1377,  -121,  -121,  -121,
    -121,  -121,    28,    28,  -121,  1445,  -121,    -1,  1377,  1377,
    1377,  1377,  1377,   233,   209,  1377,    28,  1377,  1377,  1982,
    1377,  1377,    84,   232,  1377,  1377,  -121,  -121,  -121,  1377,
    1377,  1377,  1377,  1377,  2056,  1377,  1472,  1982,    56,    -3,
    1712,    52,   393,  1666,    84,   233,   233,  1513,  1377,  1377,
    1377,  1377,  1377,  1377,  1377,   235,  1377,  1377,  1377,  1377,
    1377,  1377,  1377,  1377,  1377,  1377,  1377,  1377,  1336,  1377,
    1377,   236,  1377,  1377,    28,  1377,  1377,  -121,   237,     2,
     -12,   237,   224,   237,   224,    61,  1982,     9,   214,    33,
     239,  1982,  1982,  1982,  1982,  1982,   108,  -121,    53,  1377,
    1982,  1982,  1982,    78,   240,  1982,  1982,  1982,  1982,  1982,
    1982,     5,  1757,  -121,    85,  -121,  1377,   242,  -121,   169,
     244,  -121,  -121,   122,   129,    67,  1802,  2024,  2024,  2024,
      62,    62,    62,    62,   193,  1982,   111,   111,    84,    84,
      84,  2056,  2056,  2056,    62,    62,  1982,  -121,  1847,    60,
     130,  -121,  1982,     6,     3,  1614,   191,  1982,  -121,    28,
    -121,  1377,   251,   204,   205,  -121,  -121,    28,  1377,   241,
     233,   207,  -121,  1377,    28,   212,  1472,  1982,  -121,  1377,
    -121,     0,    75,  1377,   213,  1377,   497,  1377,  -121,  -121,
    -121,  -121,   237,  1982,  -121,   233,   233,     8,  1982,   206,
    -121,  -121,  1892,   237,  -121,  -121,   191,   217,  -121,    28,
    -121,  1937,  -121,   142,   223,  1982,   150,   162,  1377,    28,
     555,    28,   613,    28,   671,   237,   167,   729,   219,   787,
    -121,   220,   250,    63,  1982,    19,   228,   237,   238,    21,
    -121,  -121,    28,  -121,  -121,  -121,  -121,    28,   227,  -121,
    -121,   229,   234,   245,   845,   237,   903,   961,   237,    28,
    1019,  -121,  -121,  -121,  -121,  -121,  -121,    30,  -121,  1077,
    1135,  1193,   246,  -121,  -121,  -121,  -121,  1251,  -121
  };

  const unsigned char
  Parser::yydefact_[] =
  {
     128,    88,     0,     2,     5,     6,     8,     7,     0,     0,
       0,     0,     0,     0,     0,    90,    91,    92,     3,     4,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      47,     0,   128,     0,     0,     0,     0,     0,    93,     0,
      60,     0,     0,     0,     1,     0,    47,    75,    76,    77,
      78,    79,     0,     0,    74,     0,    65,     0,     0,     0,
       0,     0,     0,    44,     7,     0,     0,     0,     0,    89,
       0,     0,    24,    52,     0,    47,    59,    50,    53,     0,
       0,     0,     0,     0,    39,     0,     0,    48,     0,     7,
       0,     0,    88,     0,    25,    44,    44,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    47,
      47,     0,     0,    47,     0,     0,     0,   129,    67,     0,
       0,   101,   103,   102,   104,     7,    97,     0,    53,     0,
       0,   122,   123,   124,   126,   125,    40,    45,     0,     0,
     114,   115,   116,     0,     0,   117,   118,   119,   121,   120,
     127,     7,     0,    82,     0,    34,     0,     0,    29,     0,
       0,   105,    54,     0,     0,     7,     0,    26,    27,    28,
      20,    22,    21,    23,     0,    95,     9,    10,    11,    12,
      13,    14,    15,    16,    18,    19,    94,   128,     0,     0,
       0,    30,    84,     0,     0,     0,    96,    85,    55,     0,
      35,     0,     0,     0,     0,    71,    66,     0,     0,    57,
       0,     0,    51,     0,     0,     0,     0,    49,    86,     0,
      87,     0,     0,     0,     0,    47,    88,     0,    33,    32,
      36,    56,    68,    99,   100,    44,    44,    42,    41,     0,
      46,   128,     0,    80,   128,    83,    98,     0,   128,     0,
     128,     0,   128,     0,   106,    17,     0,     0,     0,     0,
      88,     0,    88,     0,    88,    61,     0,    88,     0,    88,
      31,     0,    69,     0,    43,     0,   110,    81,   112,     0,
      37,   128,     0,    63,   128,   108,   128,     0,     0,   128,
      58,     0,     0,     0,    88,    62,    88,    88,    70,     0,
      88,   128,   128,   128,    64,   109,   107,     0,    72,    88,
      88,    88,     0,   111,   113,    38,   128,    88,    73
  };

  const short
  Parser::yypgoto_[] =
  {
    -121,   262,    65,   -93,   -42,   -34,  -121,   -21,  -121,   147,
    -121,   166,    -5,   128,    74,  -121,  -120,  -121,  -121,   -32,
    -121
  };

  const short
  Parser::yydefgoto_[] =
  {
       0,    38,   147,   148,    88,    76,    77,    39,   276,    40,
      57,   129,    41,    55,   163,   164,    42,    91,    43,     1,
       2
  };

  const short
  Parser::yytable_[] =
  {
      92,    78,   173,   174,   130,   206,    45,   210,    73,   139,
       8,   128,   208,   241,    45,    46,   154,   154,   131,   133,
     257,   137,    14,    46,    78,   240,    44,   154,    58,   154,
      56,    78,    78,   153,   138,    73,    74,     8,   154,    66,
       3,     4,     5,     6,    64,    78,     8,   132,   134,    14,
     166,   223,    75,   258,   213,   268,   211,    33,    14,   167,
      36,   140,    18,    19,   209,   209,    66,   212,   166,   -52,
      45,   300,    71,   303,    65,    66,    45,   199,   200,    46,
      67,   203,   322,   298,    33,    46,    30,    36,    68,   105,
     128,   214,    36,    33,    34,    35,    36,   125,   107,   108,
     109,   110,   111,    78,   169,   219,   165,    59,   -52,   256,
     238,   105,   126,   233,   170,   220,   299,   121,   166,   -52,
    -130,   259,   166,     3,     4,     5,     6,     7,   260,     8,
     221,     9,    10,    11,    12,    13,    60,   225,   105,   121,
     166,    14,    15,    16,    17,    18,    19,   226,    61,   109,
     110,   111,   266,   267,   217,   218,    20,    21,    22,    23,
      24,    25,    26,    27,    28,   236,   121,    62,    29,    30,
      63,    31,    70,    32,   231,   242,    33,    34,    35,    36,
      37,   232,   239,   247,   220,    86,    45,    79,    78,    80,
     253,   220,   166,   263,   280,    46,    78,    47,    48,    49,
      50,    51,   282,    78,   166,    47,    48,    49,    50,    51,
      52,    53,   220,    81,   283,    54,    82,    85,    45,   270,
     291,    95,   272,    54,   220,   275,   274,    46,   277,   292,
     279,    96,   123,   124,    97,   285,   127,   287,    78,   289,
     146,    45,   184,   201,   235,   154,   216,   222,    78,   228,
      78,   230,    78,   126,   244,   245,   246,   269,   305,   304,
     251,   249,   306,   308,   307,   254,   262,   310,   273,   281,
     297,    78,   294,   296,   301,   317,    78,    69,   309,   319,
     320,   321,   311,    72,   302,   250,   215,   312,    78,    84,
     204,     0,    87,    90,   327,    93,    94,   229,   313,   326,
     255,     0,     0,     0,     0,     0,     0,     0,    87,     0,
       0,     0,     0,     0,     0,     0,     0,   136,     0,     0,
     141,   142,   143,   144,   145,     0,     0,    72,     0,    84,
      90,     0,   150,   151,     0,     0,   152,    87,     0,     0,
       0,   155,   156,   157,   158,   159,     0,   160,   162,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   176,
     177,   178,   179,   180,   181,   182,   183,     0,   185,   186,
     187,   188,   189,   190,   191,   192,   193,   194,   195,   196,
     198,    87,    87,     0,   202,    87,     0,   205,   207,     0,
       0,     0,     0,     0,     0,     0,     3,     4,     5,     6,
       7,     0,     8,     0,     9,    10,    11,    12,    13,     0,
       0,   198,     0,     0,    14,    15,    16,    17,    18,    19,
       0,     0,     0,     0,     0,     0,     0,     0,   227,    20,
      21,    22,    23,    24,    25,    26,    27,    28,     0,     0,
       0,    29,    30,     0,    31,     0,    32,   171,     0,    33,
      34,    35,    36,    37,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   243,     0,     0,     0,     0,     0,     0,
     248,     0,     0,     0,     0,   252,     0,     0,   162,     0,
       0,   205,     0,     0,     0,   261,     0,    87,     0,   265,
       3,     4,     5,     6,     7,     0,     8,     0,     9,    10,
      11,    12,    13,     0,     0,     0,     0,     0,    14,    15,
      16,    17,    18,    19,     0,     0,     0,     0,     0,     0,
     284,     0,     0,    20,    21,    22,    23,    24,    25,    26,
      27,    28,     0,     0,     0,    29,    30,     0,    31,     0,
      32,   264,     0,    33,    34,    35,    36,    37,     3,     4,
       5,     6,     7,     0,     8,     0,     9,    10,    11,    12,
      13,     0,     0,     0,     0,     0,    14,    15,    16,    17,
      18,    19,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    20,    21,    22,    23,    24,    25,    26,    27,    28,
       0,     0,     0,    29,    30,     0,    31,     0,    32,   286,
       0,    33,    34,    35,    36,    37,     3,     4,     5,     6,
       7,     0,     8,     0,     9,    10,    11,    12,    13,     0,
       0,     0,     0,     0,    14,    15,    16,    17,    18,    19,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    20,
      21,    22,    23,    24,    25,    26,    27,    28,     0,     0,
       0,    29,    30,     0,    31,     0,    32,   288,     0,    33,
      34,    35,    36,    37,     3,     4,     5,     6,     7,     0,
       8,     0,     9,    10,    11,    12,    13,     0,     0,     0,
       0,     0,    14,    15,    16,    17,    18,    19,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    20,    21,    22,
      23,    24,    25,    26,    27,    28,     0,     0,     0,    29,
      30,     0,    31,     0,    32,   290,     0,    33,    34,    35,
      36,    37,     3,     4,     5,     6,     7,     0,     8,     0,
       9,    10,    11,    12,    13,     0,     0,     0,     0,     0,
      14,    15,    16,    17,    18,    19,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    20,    21,    22,    23,    24,
      25,    26,    27,    28,     0,     0,     0,    29,    30,     0,
      31,     0,    32,   293,     0,    33,    34,    35,    36,    37,
       3,     4,     5,     6,     7,     0,     8,     0,     9,    10,
      11,    12,    13,     0,     0,     0,     0,     0,    14,    15,
      16,    17,    18,    19,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    20,    21,    22,    23,    24,    25,    26,
      27,    28,     0,     0,     0,    29,    30,     0,    31,     0,
      32,   295,     0,    33,    34,    35,    36,    37,     3,     4,
       5,     6,     7,     0,     8,     0,     9,    10,    11,    12,
      13,     0,     0,     0,     0,     0,    14,    15,    16,    17,
      18,    19,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    20,    21,    22,    23,    24,    25,    26,    27,    28,
       0,     0,     0,    29,    30,     0,    31,     0,    32,   314,
       0,    33,    34,    35,    36,    37,     3,     4,     5,     6,
       7,     0,     8,     0,     9,    10,    11,    12,    13,     0,
       0,     0,     0,     0,    14,    15,    16,    17,    18,    19,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    20,
      21,    22,    23,    24,    25,    26,    27,    28,     0,     0,
       0,    29,    30,     0,    31,     0,    32,   315,     0,    33,
      34,    35,    36,    37,     3,     4,     5,     6,     7,     0,
       8,     0,     9,    10,    11,    12,    13,     0,     0,     0,
       0,     0,    14,    15,    16,    17,    18,    19,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    20,    21,    22,
      23,    24,    25,    26,    27,    28,     0,     0,     0,    29,
      30,     0,    31,     0,    32,   316,     0,    33,    34,    35,
      36,    37,     3,     4,     5,     6,     7,     0,     8,     0,
       9,    10,    11,    12,    13,     0,     0,     0,     0,     0,
      14,    15,    16,    17,    18,    19,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    20,    21,    22,    23,    24,
      25,    26,    27,    28,     0,     0,     0,    29,    30,     0,
      31,     0,    32,   318,     0,    33,    34,    35,    36,    37,
       3,     4,     5,     6,     7,     0,     8,     0,     9,    10,
      11,    12,    13,     0,     0,     0,     0,     0,    14,    15,
      16,    17,    18,    19,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    20,    21,    22,    23,    24,    25,    26,
      27,    28,     0,     0,     0,    29,    30,     0,    31,     0,
      32,   323,     0,    33,    34,    35,    36,    37,     3,     4,
       5,     6,     7,     0,     8,     0,     9,    10,    11,    12,
      13,     0,     0,     0,     0,     0,    14,    15,    16,    17,
      18,    19,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    20,    21,    22,    23,    24,    25,    26,    27,    28,
       0,     0,     0,    29,    30,     0,    31,     0,    32,   324,
       0,    33,    34,    35,    36,    37,     3,     4,     5,     6,
       7,     0,     8,     0,     9,    10,    11,    12,    13,     0,
       0,     0,     0,     0,    14,    15,    16,    17,    18,    19,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    20,
      21,    22,    23,    24,    25,    26,    27,    28,     0,     0,
       0,    29,    30,     0,    31,     0,    32,   325,     0,    33,
      34,    35,    36,    37,     3,     4,     5,     6,     7,     0,
       8,     0,     9,    10,    11,    12,    13,     0,     0,     0,
       0,     0,    14,    15,    16,    17,    18,    19,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    20,    21,    22,
      23,    24,    25,    26,    27,    28,     0,     0,     0,    29,
      30,     0,    31,     0,    32,   328,     0,    33,    34,    35,
      36,    37,     3,     4,     5,     6,    64,     0,     8,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      14,     0,     0,     0,    18,    19,     0,     0,     0,     3,
       4,     5,     6,    64,    83,     8,    65,    66,     0,     0,
       0,     0,    67,     0,     0,     0,     0,    14,    30,     0,
      68,    18,    19,     0,     0,    33,    34,    35,    36,     0,
       0,     0,     0,    65,    66,     0,     0,     0,     0,    67,
       3,     4,     5,     6,    64,    30,     8,    68,     0,   197,
       0,     0,    33,    34,    35,    36,     0,     0,    14,     0,
       0,     0,    18,    19,     0,     0,     0,     3,     4,     5,
       6,    89,     0,     8,    65,    66,     0,     0,     0,     0,
      67,     0,     0,     0,     0,    14,    30,     0,    68,    18,
      19,     0,     0,    33,    34,    35,    36,     0,     0,     0,
       0,    65,    66,     0,     0,     0,     0,    67,     3,     4,
       5,     6,   135,    30,     8,    68,     0,     0,     0,     0,
      33,    34,    35,    36,     0,     0,    14,     0,     0,     0,
      18,    19,     0,     0,     0,     3,     4,     5,     6,   161,
       0,     8,    65,    66,     0,     0,     0,     0,    67,     0,
       0,     0,     0,    14,    30,     0,    68,    18,    19,     0,
       0,    33,    34,    35,    36,     0,     0,     0,     0,    65,
      66,     0,     0,     0,     0,    67,     3,     4,     5,     6,
     175,    30,     8,    68,     0,     0,     0,     0,    33,    34,
      35,    36,     0,     0,    14,     0,     0,     0,    18,    19,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      65,    66,     0,     0,     0,     0,    67,     0,     0,     0,
       0,     0,    30,     0,    68,     0,     0,     0,     0,    33,
      34,    35,    36,    98,    99,   100,   101,   102,   103,   104,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   105,
       0,     0,     0,     0,     0,     0,     0,   106,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,     0,   117,
     118,   119,     0,   120,     0,     0,     0,   121,     0,     0,
       0,     0,     0,     0,   122,    98,    99,   100,   101,   102,
     103,   104,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   105,     0,     0,     0,     0,     0,     0,     0,     0,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
       0,     0,   149,   119,     0,   120,     0,     0,     0,   121,
       0,     0,     0,     0,     0,     0,   122,    98,    99,   100,
     101,   102,   103,   104,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   105,     0,     0,     0,     0,     0,     0,
       0,     0,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,     0,     0,   149,   119,     0,   120,     0,     0,
       0,   121,   172,    98,    99,   100,   101,   102,   103,   104,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   105,
       0,     0,     0,     0,     0,     0,     0,     0,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,     0,     0,
     149,   119,     0,   120,   168,     0,     0,   121,    98,    99,
     100,   101,   102,   103,   104,     0,     0,   224,     0,     0,
       0,     0,     0,     0,   105,     0,     0,     0,     0,     0,
       0,     0,     0,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,     0,     0,   149,   119,     0,   120,     0,
       0,     0,   121,    98,    99,   100,   101,   102,   103,   104,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   105,
       0,     0,     0,     0,     0,     0,     0,     0,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,     0,     0,
     149,   119,     0,   120,   234,     0,     0,   121,    98,    99,
     100,   101,   102,   103,   104,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   105,     0,     0,     0,     0,     0,
       0,     0,     0,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   237,     0,   149,   119,     0,   120,     0,
       0,     0,   121,    98,    99,   100,   101,   102,   103,   104,
       0,     0,   271,     0,     0,     0,     0,     0,     0,   105,
       0,     0,     0,     0,     0,     0,     0,     0,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,     0,     0,
     149,   119,     0,   120,     0,     0,     0,   121,    98,    99,
     100,   101,   102,   103,   104,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   105,     0,     0,     0,     0,     0,
       0,     0,     0,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,     0,     0,   149,   119,     0,   120,   278,
       0,     0,   121,    98,    99,   100,   101,   102,   103,   104,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   105,
       0,     0,     0,     0,     0,     0,     0,     0,   107,   108,
     109,   110,   111,   112,   113,   114,   115,   116,     0,     0,
     149,   119,     0,   120,     0,     0,     0,   121,   101,   102,
     103,   104,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   105,     0,     0,     0,     0,     0,     0,     0,     0,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     101,   102,   103,   104,     0,     0,     0,     0,     0,   121,
       0,     0,     0,   105,     0,     0,     0,     0,     0,     0,
       0,     0,   107,   108,   109,   110,   111,     0,     0,     0,
     115,   116,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   121
  };

  const short
  Parser::yycheck_[] =
  {
      32,    22,    95,    96,    46,   125,     9,    19,     7,    10,
       9,    45,    10,    10,     9,    18,     8,     8,    52,    53,
      20,    55,    21,    18,    45,    19,     0,     8,    35,     8,
       7,    52,    53,    75,    55,     7,    35,     9,     8,    38,
       3,     4,     5,     6,     7,    66,     9,    52,    53,    21,
      62,    46,    51,    53,    21,    47,    47,    56,    21,    62,
      59,    62,    25,    26,    62,    62,    38,    58,    62,     8,
       9,    52,    35,    52,    37,    38,     9,   119,   120,    18,
      43,   123,    52,    20,    56,    18,    49,    59,    51,    27,
     124,    58,    59,    56,    57,    58,    59,    47,    36,    37,
      38,    39,    40,   124,    52,    52,    50,    35,    47,   229,
      50,    27,    62,    46,    62,    62,    53,    55,    62,    58,
       0,    46,    62,     3,     4,     5,     6,     7,    53,     9,
      52,    11,    12,    13,    14,    15,    35,    52,    27,    55,
      62,    21,    22,    23,    24,    25,    26,    62,    35,    38,
      39,    40,   245,   246,    46,    47,    36,    37,    38,    39,
      40,    41,    42,    43,    44,   197,    55,    35,    48,    49,
      51,    51,    35,    53,    52,   209,    56,    57,    58,    59,
      60,    52,    52,   217,    62,    51,     9,    35,   209,    35,
     224,    62,    62,   235,    52,    18,   217,    28,    29,    30,
      31,    32,    52,   224,    62,    28,    29,    30,    31,    32,
      33,    34,    62,    35,    52,    46,    35,    35,     9,   251,
      53,    51,   254,    46,    62,   259,   258,    18,   260,    62,
     262,    51,    18,     9,    51,   269,    63,   271,   259,   273,
       7,     9,     7,     7,    51,     8,     7,     7,   269,     7,
     271,     7,   273,    62,     3,    51,    51,    51,   292,   291,
      53,    20,   294,   297,   296,    53,    53,   299,    51,    46,
      20,   292,    53,    53,    46,   309,   297,    15,    51,   311,
     312,   313,    53,    21,    46,   220,   139,    53,   309,    27,
     124,    -1,    30,    31,   326,    33,    34,   169,    53,    53,
     226,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    46,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    55,    -1,    -1,
      58,    59,    60,    61,    62,    -1,    -1,    65,    -1,    67,
      68,    -1,    70,    71,    -1,    -1,    74,    75,    -1,    -1,
      -1,    79,    80,    81,    82,    83,    -1,    85,    86,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    97,
      98,    99,   100,   101,   102,   103,   104,    -1,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
     118,   119,   120,    -1,   122,   123,    -1,   125,   126,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     3,     4,     5,     6,
       7,    -1,     9,    -1,    11,    12,    13,    14,    15,    -1,
      -1,   149,    -1,    -1,    21,    22,    23,    24,    25,    26,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   166,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    -1,    -1,
      -1,    48,    49,    -1,    51,    -1,    53,    54,    -1,    56,
      57,    58,    59,    60,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   211,    -1,    -1,    -1,    -1,    -1,    -1,
     218,    -1,    -1,    -1,    -1,   223,    -1,    -1,   226,    -1,
      -1,   229,    -1,    -1,    -1,   233,    -1,   235,    -1,   237,
       3,     4,     5,     6,     7,    -1,     9,    -1,    11,    12,
      13,    14,    15,    -1,    -1,    -1,    -1,    -1,    21,    22,
      23,    24,    25,    26,    -1,    -1,    -1,    -1,    -1,    -1,
     268,    -1,    -1,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    -1,    -1,    -1,    48,    49,    -1,    51,    -1,
      53,    54,    -1,    56,    57,    58,    59,    60,     3,     4,
       5,     6,     7,    -1,     9,    -1,    11,    12,    13,    14,
      15,    -1,    -1,    -1,    -1,    -1,    21,    22,    23,    24,
      25,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      -1,    -1,    -1,    48,    49,    -1,    51,    -1,    53,    54,
      -1,    56,    57,    58,    59,    60,     3,     4,     5,     6,
       7,    -1,     9,    -1,    11,    12,    13,    14,    15,    -1,
      -1,    -1,    -1,    -1,    21,    22,    23,    24,    25,    26,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    -1,    -1,
      -1,    48,    49,    -1,    51,    -1,    53,    54,    -1,    56,
      57,    58,    59,    60,     3,     4,     5,     6,     7,    -1,
       9,    -1,    11,    12,    13,    14,    15,    -1,    -1,    -1,
      -1,    -1,    21,    22,    23,    24,    25,    26,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    -1,    -1,    -1,    48,
      49,    -1,    51,    -1,    53,    54,    -1,    56,    57,    58,
      59,    60,     3,     4,     5,     6,     7,    -1,     9,    -1,
      11,    12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,
      21,    22,    23,    24,    25,    26,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    -1,    -1,    -1,    48,    49,    -1,
      51,    -1,    53,    54,    -1,    56,    57,    58,    59,    60,
       3,     4,     5,     6,     7,    -1,     9,    -1,    11,    12,
      13,    14,    15,    -1,    -1,    -1,    -1,    -1,    21,    22,
      23,    24,    25,    26,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    -1,    -1,    -1,    48,    49,    -1,    51,    -1,
      53,    54,    -1,    56,    57,    58,    59,    60,     3,     4,
       5,     6,     7,    -1,     9,    -1,    11,    12,    13,    14,
      15,    -1,    -1,    -1,    -1,    -1,    21,    22,    23,    24,
      25,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      -1,    -1,    -1,    48,    49,    -1,    51,    -1,    53,    54,
      -1,    56,    57,    58,    59,    60,     3,     4,     5,     6,
       7,    -1,     9,    -1,    11,    12,    13,    14,    15,    -1,
      -1,    -1,    -1,    -1,    21,    22,    23,    24,    25,    26,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    -1,    -1,
      -1,    48,    49,    -1,    51,    -1,    53,    54,    -1,    56,
      57,    58,    59,    60,     3,     4,     5,     6,     7,    -1,
       9,    -1,    11,    12,    13,    14,    15,    -1,    -1,    -1,
      -1,    -1,    21,    22,    23,    24,    25,    26,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    -1,    -1,    -1,    48,
      49,    -1,    51,    -1,    53,    54,    -1,    56,    57,    58,
      59,    60,     3,     4,     5,     6,     7,    -1,     9,    -1,
      11,    12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,
      21,    22,    23,    24,    25,    26,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    -1,    -1,    -1,    48,    49,    -1,
      51,    -1,    53,    54,    -1,    56,    57,    58,    59,    60,
       3,     4,     5,     6,     7,    -1,     9,    -1,    11,    12,
      13,    14,    15,    -1,    -1,    -1,    -1,    -1,    21,    22,
      23,    24,    25,    26,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    -1,    -1,    -1,    48,    49,    -1,    51,    -1,
      53,    54,    -1,    56,    57,    58,    59,    60,     3,     4,
       5,     6,     7,    -1,     9,    -1,    11,    12,    13,    14,
      15,    -1,    -1,    -1,    -1,    -1,    21,    22,    23,    24,
      25,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      -1,    -1,    -1,    48,    49,    -1,    51,    -1,    53,    54,
      -1,    56,    57,    58,    59,    60,     3,     4,     5,     6,
       7,    -1,     9,    -1,    11,    12,    13,    14,    15,    -1,
      -1,    -1,    -1,    -1,    21,    22,    23,    24,    25,    26,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    -1,    -1,
      -1,    48,    49,    -1,    51,    -1,    53,    54,    -1,    56,
      57,    58,    59,    60,     3,     4,     5,     6,     7,    -1,
       9,    -1,    11,    12,    13,    14,    15,    -1,    -1,    -1,
      -1,    -1,    21,    22,    23,    24,    25,    26,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    -1,    -1,    -1,    48,
      49,    -1,    51,    -1,    53,    54,    -1,    56,    57,    58,
      59,    60,     3,     4,     5,     6,     7,    -1,     9,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      21,    -1,    -1,    -1,    25,    26,    -1,    -1,    -1,     3,
       4,     5,     6,     7,    35,     9,    37,    38,    -1,    -1,
      -1,    -1,    43,    -1,    -1,    -1,    -1,    21,    49,    -1,
      51,    25,    26,    -1,    -1,    56,    57,    58,    59,    -1,
      -1,    -1,    -1,    37,    38,    -1,    -1,    -1,    -1,    43,
       3,     4,     5,     6,     7,    49,     9,    51,    -1,    53,
      -1,    -1,    56,    57,    58,    59,    -1,    -1,    21,    -1,
      -1,    -1,    25,    26,    -1,    -1,    -1,     3,     4,     5,
       6,     7,    -1,     9,    37,    38,    -1,    -1,    -1,    -1,
      43,    -1,    -1,    -1,    -1,    21,    49,    -1,    51,    25,
      26,    -1,    -1,    56,    57,    58,    59,    -1,    -1,    -1,
      -1,    37,    38,    -1,    -1,    -1,    -1,    43,     3,     4,
       5,     6,     7,    49,     9,    51,    -1,    -1,    -1,    -1,
      56,    57,    58,    59,    -1,    -1,    21,    -1,    -1,    -1,
      25,    26,    -1,    -1,    -1,     3,     4,     5,     6,     7,
      -1,     9,    37,    38,    -1,    -1,    -1,    -1,    43,    -1,
      -1,    -1,    -1,    21,    49,    -1,    51,    25,    26,    -1,
      -1,    56,    57,    58,    59,    -1,    -1,    -1,    -1,    37,
      38,    -1,    -1,    -1,    -1,    43,     3,     4,     5,     6,
       7,    49,     9,    51,    -1,    -1,    -1,    -1,    56,    57,
      58,    59,    -1,    -1,    21,    -1,    -1,    -1,    25,    26,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      37,    38,    -1,    -1,    -1,    -1,    43,    -1,    -1,    -1,
      -1,    -1,    49,    -1,    51,    -1,    -1,    -1,    -1,    56,
      57,    58,    59,    11,    12,    13,    14,    15,    16,    17,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    47,
      48,    49,    -1,    51,    -1,    -1,    -1,    55,    -1,    -1,
      -1,    -1,    -1,    -1,    62,    11,    12,    13,    14,    15,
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
      43,    44,    45,    46,    -1,    48,    49,    -1,    51,    -1,
      -1,    -1,    55,    11,    12,    13,    14,    15,    16,    17,
      -1,    -1,    20,    -1,    -1,    -1,    -1,    -1,    -1,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    -1,
      48,    49,    -1,    51,    -1,    -1,    -1,    55,    11,    12,
      13,    14,    15,    16,    17,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    48,    49,    -1,    51,    52,
      -1,    -1,    55,    11,    12,    13,    14,    15,    16,    17,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    27,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    45,    -1,    -1,
      48,    49,    -1,    51,    -1,    -1,    -1,    55,    14,    15,
      16,    17,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      14,    15,    16,    17,    -1,    -1,    -1,    -1,    -1,    55,
      -1,    -1,    -1,    27,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    36,    37,    38,    39,    40,    -1,    -1,    -1,
      44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    55
  };

  const signed char
  Parser::yystos_[] =
  {
       0,    85,    86,     3,     4,     5,     6,     7,     9,    11,
      12,    13,    14,    15,    21,    22,    23,    24,    25,    26,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    48,
      49,    51,    53,    56,    57,    58,    59,    60,    67,    73,
      75,    78,    82,    84,     0,     9,    18,    28,    29,    30,
      31,    32,    33,    34,    46,    79,     7,    76,    35,    35,
      35,    35,    35,    51,     7,    37,    38,    43,    51,    67,
      35,    35,    67,     7,    35,    51,    71,    72,    73,    35,
      35,    35,    35,    35,    67,    35,    51,    67,    70,     7,
      67,    83,    85,    67,    67,    51,    51,    51,    11,    12,
      13,    14,    15,    16,    17,    27,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    45,    47,    48,    49,
      51,    55,    62,    18,     9,    47,    62,    63,    71,    77,
      70,    71,    78,    71,    78,     7,    67,    71,    73,    10,
      62,    67,    67,    67,    67,    67,     7,    68,    69,    48,
      67,    67,    67,    70,     8,    67,    67,    67,    67,    67,
      67,     7,    67,    80,    81,    50,    62,    62,    52,    52,
      62,    54,    56,    69,    69,     7,    67,    67,    67,    67,
      67,    67,    67,    67,     7,    67,    67,    67,    67,    67,
      67,    67,    67,    67,    67,    67,    67,    53,    67,    70,
      70,     7,    67,    70,    77,    67,    82,    67,    10,    62,
      19,    47,    58,    21,    58,    75,     7,    46,    47,    52,
      62,    52,     7,    46,    20,    52,    62,    67,     7,    79,
       7,    52,    52,    46,    52,    51,    85,    46,    50,    52,
      19,    10,    71,    67,     3,    51,    51,    71,    67,    20,
      68,    53,    67,    71,    53,    80,    82,    20,    53,    46,
      53,    67,    53,    70,    54,    67,    69,    69,    47,    51,
      85,    20,    85,    51,    85,    71,    74,    85,    52,    85,
      52,    46,    52,    52,    67,    71,    54,    71,    54,    71,
      54,    53,    62,    54,    53,    54,    53,    20,    20,    53,
      52,    46,    46,    52,    85,    71,    85,    85,    71,    51,
      85,    53,    53,    53,    54,    54,    54,    71,    54,    85,
      85,    85,    52,    54,    54,    54,    53,    85,    54
  };

  const signed char
  Parser::yyr1_[] =
  {
       0,    66,    67,    67,    67,    67,    67,    67,    67,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      67,    67,    67,    67,    67,    67,    67,    67,    67,    67,
      68,    68,    68,    68,    69,    69,    69,    70,    70,    70,
      71,    71,    72,    72,    73,    73,    73,    73,    73,    73,
      73,    74,    74,    75,    75,    76,    76,    77,    77,    78,
      78,    78,    78,    78,    79,    79,    79,    79,    79,    79,
      80,    80,    81,    81,    82,    82,    83,    83,    84,    84,
      84,    84,    84,    84,    84,    84,    84,    84,    84,    84,
      84,    84,    84,    84,    84,    84,    84,    84,    84,    84,
      84,    84,    84,    84,    84,    84,    84,    84,    84,    84,
      84,    84,    84,    84,    84,    84,    84,    84,    85,    85,
      86
  };

  const signed char
  Parser::yyr2_[] =
  {
       0,     2,     1,     1,     1,     1,     1,     1,     1,     3,
       3,     3,     3,     3,     3,     3,     3,     5,     3,     3,
       3,     3,     3,     3,     2,     2,     3,     3,     3,     3,
       3,     6,     4,     4,     3,     4,     4,     7,    11,     2,
       1,     3,     3,     5,     0,     1,     3,     0,     1,     3,
       1,     3,     1,     1,     3,     4,     4,     4,     8,     2,
       1,     1,     3,     7,     9,     1,     3,     1,     3,     7,
       9,     4,    10,    14,     1,     1,     1,     1,     1,     1,
       3,     5,     1,     3,     3,     3,     3,     3,     0,     2,
       1,     1,     1,     1,     3,     3,     3,     3,     5,     5,
       5,     3,     3,     3,     3,     3,     5,     9,     7,     9,
       7,    11,     7,    11,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     0,     3,
       1
  };


#if YYDEBUG
  // YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
  // First, the terminals, then, starting at \a YYNTOKENS, nonterminals.
  const char*
  const Parser::yytname_[] =
  {
  "\"end of file\"", "error", "\"invalid token\"", "INTEGER", "DECIMAL",
  "STRING", "IMPORT", "IDENTIFIER", "\"::\"", "\"<|\"", "\"|>\"", "\"||\"",
  "\"&&\"", "\"^^\"", "\"<=\"", "\"==\"", "\">=\"", "\"!=\"", "\"<{\"",
  "\"}>\"", "\"->\"", "\"@?\"", "\"@<\"", "\"$^\"", "\"$!\"", "\"@$\"",
  "\"#$\"", "\".$\"", "\"^:\"", "\"~:\"", "\"!:\"", "\"!^:\"", "\"!~:\"",
  "\":=\"", "\"!:=\"", "\"^=\"", "'+'", "'-'", "'*'", "'/'", "'%'", "'^'",
  "'|'", "'&'", "'<'", "'>'", "':'", "'='", "'?'", "'['", "']'", "'('",
  "')'", "'{'", "'}'", "'.'", "'`'", "'!'", "'@'", "'#'", "'$'", "'~'",
  "','", "';'", "TYPE_REDUCE", "UNARY", "$accept", "expr",
  "func_arg_declare", "func_arg_declare_list", "expr_list", "type",
  "base_type", "complex_type", "type_list", "class",
  "template_arg_declare_list", "template_arg_list", "anonymous_template",
  "declare", "cast_stmt", "cast_stmt_list", "tuple", "id_tuple_list",
  "stmt", "scope", "start", YY_NULLPTR
  };
#endif


#if YYDEBUG
  const unsigned char
  Parser::yyrline_[] =
  {
       0,    83,    83,    84,    85,    86,    87,    88,    89,    90,
      91,    92,    93,    94,    95,    96,    97,    98,    99,   100,
     101,   102,   103,   104,   105,   106,   107,   108,   109,   110,
     111,   112,   113,   114,   115,   116,   117,   118,   119,   120,
     122,   123,   124,   125,   128,   131,   132,   134,   135,   136,
     138,   139,   141,   142,   144,   145,   146,   147,   148,   149,
     150,   152,   153,   155,   156,   158,   159,   161,   162,   165,
     166,   167,   168,   169,   171,   172,   173,   174,   175,   176,
     178,   179,   181,   182,   186,   187,   189,   190,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,   212,   213,
     214,   215,   216,   217,   218,   219,   220,   221,   222,   223,
     224,   225,   226,   227,   228,   229,   230,   231,   232,   233,
     235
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
#line 2909 "src/generated/ast_parser.cpp"

#line 236 "src/syntax.ast.y"

