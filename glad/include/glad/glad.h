#ifndef __GLAD_H__
#define __GLAD_H__

#define GL_GLEXT_PROTOTYPES 1
#define APIENTRY
#define APIENTRYP APIENTRY *
#define GLAPI extern

#include <GL/gl.h>
#include <GL/glcorearb.h>
#include <GL/glext.h>

#define GLAD_GL_VERSION_1_0 1
#define GLAD_GL_VERSION_3_3 1

typedef int (*GLADloadproc)(const char *name);

#ifdef __cplusplus
extern "C" {
#endif

static int gladLoadGL(GLADloadproc load) {
    (void)load;
    return 1;
}

static int gladLoadGLLoader(GLADloadproc load) {
    return gladLoadGL(load);
}

#ifdef __cplusplus
}
#endif

#endif // __GLAD_H_
