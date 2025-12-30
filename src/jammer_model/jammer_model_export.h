
#ifndef JAMMER_MODEL_EXPORT_H
#define JAMMER_MODEL_EXPORT_H

#ifdef JAMMER_MODEL_STATIC_DEFINE
#  define JAMMER_MODEL_EXPORT
#  define JAMMER_MODEL_NO_EXPORT
#else
#  ifndef JAMMER_MODEL_EXPORT
#    ifdef jammer_model_EXPORTS
        /* We are building this library */
#      define JAMMER_MODEL_EXPORT __declspec(dllexport)
#    else
        /* We are using this library */
#      define JAMMER_MODEL_EXPORT __declspec(dllimport)
#    endif
#  endif

#  ifndef JAMMER_MODEL_NO_EXPORT
#    define JAMMER_MODEL_NO_EXPORT 
#  endif
#endif

#ifndef JAMMER_MODEL_DEPRECATED
#  define JAMMER_MODEL_DEPRECATED __declspec(deprecated)
#endif

#ifndef JAMMER_MODEL_DEPRECATED_EXPORT
#  define JAMMER_MODEL_DEPRECATED_EXPORT JAMMER_MODEL_EXPORT JAMMER_MODEL_DEPRECATED
#endif

#ifndef JAMMER_MODEL_DEPRECATED_NO_EXPORT
#  define JAMMER_MODEL_DEPRECATED_NO_EXPORT JAMMER_MODEL_NO_EXPORT JAMMER_MODEL_DEPRECATED
#endif

/* NOLINTNEXTLINE(readability-avoid-unconditional-preprocessor-if) */
#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef JAMMER_MODEL_NO_DEPRECATED
#    define JAMMER_MODEL_NO_DEPRECATED
#  endif
#endif

#endif /* JAMMER_MODEL_EXPORT_H */
