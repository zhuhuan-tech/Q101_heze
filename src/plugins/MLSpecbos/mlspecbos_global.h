#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(MLSPECBOS_LIB)
#  define MLSPECBOS_EXPORT Q_DECL_EXPORT
# else
#  define MLSPECBOS_EXPORT Q_DECL_IMPORT
# endif
#else
# define MLSPECBOS_EXPORT
#endif
