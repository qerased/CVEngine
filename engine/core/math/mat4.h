#ifndef MAT4_H
#define MAT4_H

#include <cmath>

#include "vec3.h"

namespace eng::core::math
{
    struct mat4
    {
        float m[16]; /// column-major

        static mat4 identity ()
        {
            mat4 ret{};
            ret.m[0] = 1.;
            ret.m[5] = 1.;
            ret.m[10] = 1.;
            ret.m[15] = 1.;
            return ret;
        }

        static mat4 translate (const vec3 & t)
        {
            mat4 ret = identity ();
            ret.m[12] = t.x;
            ret.m[13] = t.y;
            ret.m[14] = t.z;
            return ret;
        }

        static mat4 scale (const vec3 & s)
        {
            mat4 ret = identity ();
            ret.m[0] = s.x;
            ret.m[5] = s.y;
            ret.m[10] = s.z;
            return ret;
        }

        static mat4 rotateX (float ang)
        {
            mat4 ret = identity ();
            float c = cosf (ang);
            float s = sinf (ang);
            ret.m[5]  =  c; ret.m[6]  = s;
            ret.m[9]  = -s; ret.m[10] = c;
            return ret;
        }

        static mat4 rotateY (float ang)
        {
            mat4 ret = identity ();
            float c = cosf (ang);
            float s = sinf (ang);
            ret.m[0]  =  c; ret.m[2]  =  s;
            ret.m[8]  = -s; ret.m[10] =  c;
            return ret;
        }

        static mat4 rotateZ (float ang)
        {
            mat4 ret = identity ();
            float c = cosf (ang);
            float s = sinf (ang);
            ret.m[0] = c; ret.m[1]  = s;
            ret.m[4] = -s; ret.m[5] = c;
            return ret;
        }

        static mat4 perspective (float fovy_deg, float aspect, float z_near, float z_far)
        {
            float f = 1. / std::tan (fovy_deg * M_PI / 180. * 0.5f);
            mat4 ret{};
            ret.m[0] = f / aspect;
            ret.m[5] = f;
            ret.m[10] = (z_far + z_near) / (z_near - z_far);
            ret.m[11] = -1;
            ret.m[14] = (2. * z_far * z_near) / (z_near - z_far);
            return ret;
        }

        static mat4 look_at (const vec3 & eye, const vec3 & target, const vec3 & up)
        {
            vec3 f = vec3::normalize (target - eye);
            vec3 s = vec3::normalize (vec3::cross (f, up));
            vec3 u = vec3::cross (s, f);

            mat4 ret = identity ();

            ret.m[0] =  s.x; ret.m[4] = s.y;  ret.m[8] = s.z;
            ret.m[1] =  u.x; ret.m[5] = u.y;  ret.m[9] = u.z;
            ret.m[2] = -f.x; ret.m[6] = -f.y; ret.m[10] = -f.z;

            ret.m[12] = -(s * eye);
            ret.m[13] = -(u * eye);
            ret.m[14] =  (f * eye);

            return ret;
        }

        static mat4 mul (const mat4 & a, const mat4 & b)
        {
            mat4 ret{};
            for (int i = 0; i < 4; i++)
                for (int j = 0; j < 4; j++)
                {
                    ret.m[i * 4 + j] =
                        a.m[0 * 4 + j] * b.m[i * 4 + 0] +
                        a.m[1 * 4 + j] * b.m[i * 4 + 1] +
                        a.m[2 * 4 + j] * b.m[i * 4 + 2] +
                        a.m[3 * 4 + j] * b.m[i * 4 + 3];
                }
            return ret;
        }

        vec3 transform_point (const vec3 & point, float & w) const
        {
            float x = point.x, y = point.y, z = point.z;
            float X = m[0] * x + m[4] * y + m[8]  * z + m[12] * 1.;
            float Y = m[1] * x + m[5] * y + m[9]  * z + m[13] * 1.;
            float Z = m[2] * x + m[6] * y + m[10] * z + m[14] * 1.;
            float W = m[3] * x + m[7] * y + m[11] * z + m[15] * 1.;

            w = W;
            return vec3 (X, Y, Z);
        }
    };
}

#endif // MAT4_H