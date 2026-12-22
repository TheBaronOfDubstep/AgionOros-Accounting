AC_INIT([accounting], [0.0.1])
AM_INIT_AUTOMAKE([foreign subdir-objects])

AC_LANG([C++])
AC_PROG_CXX
AC_CHECK_HEADERS([cstdint], [], [AC_MSG_ERROR([Missing required C++ header: cstdint])])
AC_CHECK_HEADERS([string], [], [AC_MSG_ERROR([Missing required C++ header: string])])
AC_CHECK_HEADERS([iostream], [], [AC_MSG_ERROR([Missing required C++ header: iostream])])
AC_CHECK_HEADER([sqlite3.h], [], [AC_MSG_ERROR([Missing required c++ header: SQLite3])])
AC_CHECK_LIB([sqlite3], [sqlite3_open], [], [AC_MSG_ERROR([Missing required library: SQLite3])])

AC_CONFIG_FILES([Makefile])

AC_OUTPUT
