# Math Module

The Math module provides vector types, matrix types, mathematical constants, and utility functions commonly used throughout SGL applications.

Unlike some other SGL modules, Math components are included individually based on project requirements.

Examples:

```cpp
#include <sgl/math/vec2.h>
#include <sgl/math/vec3.h>
#include <sgl/math/mat4.h>
#include <sgl/math/math_utils.h>
#include <sgl/math/constants.h>
```

---

# Overview

The Math module provides:

* 2D, 3D, and 4D vectors
* 3×3 and 4×4 matrices
* Vector arithmetic
* Dot and cross products
* Normalization utilities
* Mathematical constants
* Interpolation and clamping helpers

---

# Constants

Include:

```cpp
#include <sgl/math/constants.h>
```

## Available Constants

```cpp
sgl::PI
```

Mathematical π.

---

```cpp
sgl::TWO_PI
```

Twice π.

---

```cpp
sgl::HALF_PI
```

Half π.

---

```cpp
sgl::DEG2RAD
```

Multiplier used to convert degrees to radians.

---

```cpp
sgl::RAD2DEG
```

Multiplier used to convert radians to degrees.

---

## radians

```cpp
float radians(
    float degrees
);
```

Converts degrees to radians.

Example:

```cpp
float angle =
    sgl::radians(90.0f);
```

---

## degrees

```cpp
float degrees(
    float radians
);
```

Converts radians to degrees.

Example:

```cpp
float angle =
    sgl::degrees(
        sgl::PI
    );
```

---

# Utility Functions

Include:

```cpp
#include <sgl/math/math_utils.h>
```

## clamp

```cpp
template<typename T>
T clamp(
    T value,
    T min,
    T max
);
```

Restricts a value to a specified range.

Example:

```cpp
float health =
    sgl::clamp(
        health,
        0.0f,
        100.0f
    );
```

---

## lerp

```cpp
template<typename T>
T lerp(
    T a,
    T b,
    float t
);
```

Performs linear interpolation.

Example:

```cpp
float value =
    sgl::lerp(
        0.0f,
        100.0f,
        0.5f
    );
```

---

## absf

```cpp
float absf(
    float value
);
```

Returns the absolute value of a floating-point number.

---

## minf

```cpp
float minf(
    float a,
    float b
);
```

Returns the smaller of two values.

---

## maxf

```cpp
float maxf(
    float a,
    float b
);
```

Returns the larger of two values.

---

## nearlyEqual

```cpp
bool nearlyEqual(
    float a,
    float b,
    float epsilon = 0.0001f
);
```

Compares two floating-point values using an epsilon tolerance.

Example:

```cpp
if(
    sgl::nearlyEqual(
        a,
        b
    )
)
{
}
```

---

# Vec2

Include:

```cpp
#include <sgl/math/vec2.h>
```

Represents a two-dimensional vector.

## Members

```cpp
float x;
float y;
```

---

## Constructors

```cpp
Vec2()
```

Creates a zero vector.

---

```cpp
Vec2(
    float x,
    float y
)
```

Creates a vector with the specified components.

---

## Arithmetic Operators

```cpp
+
-
*
/
+=
-=
*=
/=
```

Supported for vector arithmetic and scalar multiplication/division.

Example:

```cpp
sgl::Vec2 a(10, 20);
sgl::Vec2 b(5, 2);

sgl::Vec2 c = a + b;
```

---

## length

```cpp
float length() const;
```

Returns vector magnitude.

---

## lengthSquared

```cpp
float lengthSquared() const;
```

Returns squared vector magnitude.

---

## normalized

```cpp
Vec2 normalized() const;
```

Returns a normalized copy.

---

## normalize

```cpp
void normalize();
```

Normalizes the vector in place.

---

## dot

```cpp
float dot(
    const Vec2& other
) const;
```

Computes the dot product.

---

# Vec3

Include:

```cpp
#include <sgl/math/vec3.h>
```

Represents a three-dimensional vector.

## Members

```cpp
float x;
float y;
float z;
```

---

## Operations

Supports all Vec2 operations plus:

### cross

```cpp
Vec3 cross(
    const Vec3& other
) const;
```

Computes the cross product.

Example:

```cpp
sgl::Vec3 normal =
    a.cross(b);
```

---

# Vec4

Include:

```cpp
#include <sgl/math/vec4.h>
```

Represents a four-dimensional vector.

## Members

```cpp
float x;
float y;
float z;
float w;
```

Supports:

```cpp
+
-
*
/
+=
-=
*=
/=
length()
lengthSquared()
normalized()
normalize()
dot()
```

---

# Mat3

Include:

```cpp
#include <sgl/math/mat3.h>
```

Represents a 3×3 matrix.

## identity

```cpp
static Mat3 identity();
```

Creates an identity matrix.

Example:

```cpp
sgl::Mat3 mat =
    sgl::Mat3::identity();
```

---

## Matrix Multiplication

```cpp
Mat3 operator*(
    const Mat3&
) const;
```

Multiplies two matrices.

---

## Vector Transformation

```cpp
Vec2 operator*(
    const Vec2&
) const;
```

Transforms a Vec2 using the matrix.

---

# Mat4

Include:

```cpp
#include <sgl/math/mat4.h>
```

Represents a 4×4 matrix.

## identity

```cpp
static Mat4 identity();
```

Creates an identity matrix.

---

## Matrix Multiplication

```cpp
Mat4 operator*(
    const Mat4&
) const;
```

Multiplies two matrices.

---

## Vec4 Transformation

```cpp
Vec4 operator*(
    const Vec4&
) const;
```

Transforms a Vec4 using the matrix.

---

## Vec3 Transformation

```cpp
Vec3 operator*(
    const Vec3&
) const;
```

Transforms a Vec3 using homogeneous coordinates and performs perspective division when possible.

---

# Example

```cpp
#include <sgl/math/vec3.h>
#include <sgl/math/mat4.h>

int main()
{
    sgl::Vec3 position(
        1.0f,
        2.0f,
        3.0f
    );

    sgl::Vec3 direction(
        0.0f,
        1.0f,
        0.0f
    );

    float dot =
        position.dot(
            direction
        );

    sgl::Mat4 transform =
        sgl::Mat4::identity();

    sgl::Vec3 result =
        transform * position;

    return 0;
}
```
