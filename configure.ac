AC_INIT([accounting], [0.0.1])
AM_INIT_AUTOMAKE([foreign subdir-objects])

AC_LANG([C++])
AC_PROG_CXX
AC_PROG_AWK 
native=`LC_ALL=C $CXX -march=native -Q --help=target 2>/dev/null` 
AS_ECHO_N(["checking processor architecture... "])
MARCH=`echo "$native" | $AWK '$1 == "-march=" { print $2; exit }'` 
AS_IF([test -z "$MARCH"], [AC_MSG_ERROR([cannot detect cpu architecture])])
AS_ECHO(["$MARCH"])
AS_ECHO_N(["checking processor architecture tuning... "])
MTUNE=`echo "$native" | $AWK '$1 == "-mtune=" { print $2; exit }'` 
AS_IF([test -z "$MTUNE"], [AC_MSG_ERROR([cannot detect cpu architecture tuning])])
AS_ECHO(["$MTUNE"])
AC_SUBST([MARCH])
AC_SUBST([MTUNE])
AC_CHECK_HEADERS([cstdint], [], [AC_MSG_ERROR([Missing required C++ header: cstdint])])
AC_CHECK_HEADERS([string], [], [AC_MSG_ERROR([Missing required C++ header: string])])
AC_CHECK_HEADERS([iostream], [], [AC_MSG_ERROR([Missing required C++ header: iostream])])
AC_CHECK_HEADER([sqlite3.h], [], [AC_MSG_ERROR([Missing required c++ header: SQLite3])])
AC_CHECK_LIB([sqlite3], [sqlite3_open], [], [AC_MSG_ERROR([Missing required library: SQLite3])])

AC_ARG_WITH([dbdir], [AS_HELP_STRING([--with-dbdir=DIR], [Database directory @<:@/var/db/accounting@:>@])],[DBDIR=$withval],[DBDIR=/var/db/accounting])
AS_CASE([$DBDIR], [/*], [], [AC_MSG_ERROR([Required database directory must be absolute])])
AC_SUBST([DBDIR])
AC_CONFIG_FILES([Makefile])

AC_OUTPUT
