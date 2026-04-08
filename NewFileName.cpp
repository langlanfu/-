#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include <algorithm>
#include <fstream>

const float INF = std::numeric_limits<float>::infinity();
const float PI = 3.14159265358979323846f;

struct Vec3 {
    float x, y, z;//嵌套三维数组吗？
    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

	Vec3 operator+(const Vec3& v) const { return Vec3(x + v.x, y + v.y, z + v.z); }//重载加法运算符，使得两个Vec3对象相加时能够得到一个新的Vec3对象，表示对应分量的和。如何实现的
    Vec3 operator-(const Vec3& v) const { return Vec3(x - v.x, y - v.y, z - v.z); }
    Vec3 operator*(float t) const { return Vec3(x * t, y * t, z * t); }
	Vec3 operator*(const Vec3& v) const { return Vec3(x * v.x, y * v.y, z * v.z); }//重载乘法运算符，使得一个Vec3对象与一个标量相乘时能够得到一个新的Vec3对象，表示对应分量的乘积。
	float length() const { return std::sqrt(x * x + y * y + z * z); }//计算向量的长度（模），使用欧几里得距离公式。length是一个成员函数，返回当前Vec3对象的长度。它通过计算x、y和z分量的平方和的平方根来得到长度。
	//归一化向量，使其长度为1。normalize是一个成员函数，返回一个新的Vec3对象，表示当前Vec3对象的归一化版本。它首先计算当前向量的长度，如果长度大于0，则将每个分量除以长度来得到归一化的向量。如果长度为0，则返回一个零向量。是不是求单位向量？
    Vec3 normalize() const { float l = length(); if (l > 0.0f) return Vec3(x / l, y / l, z / l); return Vec3(0.0f, 0.0f, 0.0f); }
	//点积（内积）计算，返回当前Vec3对象与另一个Vec3对象v的点积。点积是通过将对应分量相乘并求和来计算的。点积的作用是衡量两个向量之间的相似度，或者在计算光照时用于计算法线与光源方向之间的关系。
    float dot(const Vec3& v) const { return x * v.x + y * v.y + z * v.z; }//x是当前对象的x分量，v.x是传入参数对象的x分量
};
//typedef是C++中的一个关键字，用于为现有类型创建新的类型别名。通过使用typedef，可以为复杂的类型定义一个更简洁、更易读的名称，从而提高代码的可读性和可维护性。在这个代码中，typedef Vec3 Point; 和 typedef Vec3 Color; 分别将Vec3类型定义为Point和Color，使得在代码中可以使用Point来表示三维空间中的点，使用Color来表示颜色。这种做法有助于提高代码的语义清晰度，因为在不同的上下文中，使用不同的类型别名可以更直观地表达数据的含义和用途。
//Point和Color是Vec3的别名，分别用于表示三维空间中的点和颜色。这样做有助于提高代码的可读性和语义清晰度，因为在某些上下文中，使用Point来表示位置更直观，而Color则可以用于表示颜色等其他用途。
typedef Vec3 Point;//将Vec3类型定义为Point，表示三维空间中的点。这样做是为了代码的可读性和语义清晰，使得在代码中使用Point来表示位置，而Vec3则可以表示向量或颜色等其他用途。可以在类型后加Point来定义吗？是的，typedef Vec3 Point; 这行代码将Vec3类型定义为Point，使得在代码中可以使用Point来表示三维空间中的点。这样做有助于提高代码的可读性和语义清晰度，因为在某些上下文中，使用Point来表示位置更直观，而Vec3则可以用于表示向量或颜色等其他用途。
typedef Vec3 Color;//将Vec3类型定义为Color，表示颜色。这样做是为了代码的可读性和语义清晰，使得在代码中使用Color来表示颜色，而Vec3则可以表示向量或点等其他用途。可以在类型后加Color来定义吗？是的，typedef Vec3 Color; 这行代码将Vec3类型定义为Color，使得在代码中可以使用Color来表示颜色。这样做有助于提高代码的可读性和语义清晰度，因为在某些上下文中，使用Color来表示颜色更直观，而Vec3则可以用于表示向量或点等其他用途。

struct Ray {
	Point origin;//是创建了一个新对象吗？是的，Point origin; 这行代码在Ray结构体中定义了一个成员变量origin，它是一个Point类型的对象。每当创建一个Ray对象时，都会包含一个origin成员变量，用于表示射线的起点位置。这个origin成员变量是Ray对象的一部分，每个Ray对象都有自己的origin值，可以通过访问Ray对象的origin成员来获取或设置射线的起点位置。
	Vec3 direction;//是创建了一个新对象吗？是的，Vec3 direction; 这行代码在Ray结构体中定义了一个成员变量direction，它是一个Vec3类型的对象。每当创建一个Ray对象时，都会包含一个direction成员变量，用于表示射线的方向。这个direction成员变量是Ray对象的一部分，每个Ray对象都有自己的direction值，可以通过访问Ray对象的direction成员来获取或设置射线的方向。
};

struct Sphere {
	Point center;// 这行代码在Sphere结构体中定义了一个成员变量center，它是一个Point类型的对象。每当创建一个Sphere对象时，都会包含一个center成员变量，用于表示球体的中心位置。这个center成员变量是Sphere对象的一部分，每个Sphere对象都有自己的center值，可以通过访问Sphere对象的center成员来获取或设置球体的中心位置。
    float radius;//半径
	Color color;//颜色，这行代码在Sphere结构体中定义了一个成员变量color，它是一个Color类型的对象。每当创建一个Sphere对象时，都会包含一个color成员变量，用于表示球体的颜色。这个color成员变量是Sphere对象的一部分，每个Sphere对象都有自己的color值，可以通过访问Sphere对象的color成员来获取或设置球体的颜色。
	//射线与球体的交点计算，返回一个布尔值，表示射线是否与球体相交。如果相交，还会通过hit参数返回交点位置，通过t参数返回从射线起点到交点的距离。这个函数使用了几何学中的射线-球体交点计算方法，首先计算射线起点与球体中心之间的向量oc，然后根据射线方向和oc计算出a、b和c的值，最后通过求解二次方程来判断是否有交点，并计算出交点的位置和距离。
    bool intersect(const Ray& ray, Point& hit, float& t) const {
        Vec3 oc = ray.origin - center;
		float a = ray.direction.dot(ray.direction);//计算射线方向向量的点积，得到a的值。这个值用于后续的求解二次方程。
        float b = 2.0f * oc.dot(ray.direction);//b为什么这样算
		float c = oc.dot(oc) - radius * radius;//c为什么这样算
		float discriminant = b * b - 4 * a * c;//计算二次方程的判别式，判断射线是否与球体相交。判别式的值决定了方程的根的性质：如果判别式小于0，表示没有实数解，即射线与球体没有交点；如果判别式等于0，表示有一个实数解，即射线与球体相切；如果判别式大于0，表示有两个实数解，即射线与球体有两个交点。

        if (discriminant < 0) return false;

        float sqrtd = std::sqrt(discriminant);
		t = (-b - sqrtd) / (2.0f * a);//计算二次方程的第一个解，表示射线与球体的第一个交点。这个解是通过使用求根公式计算得到的，其中-b是b的相反数，sqrtd是判别式的平方根，2.0f * a是二次项系数的两倍。这个解对应于射线与球体的第一个交点，如果t的值大于0，表示交点在射线的正方向上。
        if (t < 0) {
            t = (-b + sqrtd) / (2.0f * a);
            if (t < 0) return false;
        }

		hit = ray.origin + ray.direction * t;//计算射线与球体的交点位置。这个交点位置是通过将射线的起点origin加上射线方向direction乘以t来得到的。t表示从射线起点到交点的距离，因此通过这个计算可以得到交点在三维空间中的具体位置。
        return true;
    }
};

int main() {
    const int imageWidth = 800;
    const int imageHeight = 600;

    // 相机设置
    Point eyePosition(0, 0, 5);  // 改为 +5，相机在正Z方向
    Point lookAt(0, 0, 0);       // 看向原点

    // 光源设置
    Point lightPosition(5, 5, 5);
    float lightBrightness = 1.0f;

    // 场景物体
	std::vector<Sphere> objects;//创建一个Sphere类型的vector对象，命名为objects。这个vector用于存储场景中的球体对象。通过使用std::vector，可以动态地添加和管理多个Sphere对象，方便在渲染过程中进行遍历和交互。
	objects.push_back(Sphere{ {0, 0, 0}, 1.0f, {1, 0.2f, 0.2f} });      // 红色球体，三组数据分别是球体的中心位置、半径和颜色。中心位置为(0, 0, 0)，半径为1.0f，颜色为红色（1, 0.2f, 0.2f）。这个球体将被添加到objects向量中，成为场景中的一个物体。
    objects.push_back(Sphere{ {1.5f, 1, -1}, 0.8f, {0.2f, 1, 0.2f} });   // 绿色球体
    objects.push_back(Sphere{ {-1.5f, 0.5f, -0.5f}, 0.6f, {0.2f, 0.2f, 1} }); // 蓝色球体（新增，方便调试）

	std::vector<std::vector<Color>> pixels(imageHeight, std::vector<Color>(imageWidth));//创建一个二维vector对象，命名为pixels。这个vector用于存储渲染结果中的每个像素的颜色信息。外层vector的大小为imageHeight，表示图像的高度；内层vector的大小为imageWidth，表示图像的宽度。每个元素都是一个Color类型的对象，用于表示对应像素的颜色值。在渲染过程中，将计算每个像素的颜色并存储在这个pixels向量中，最终用于输出图像文件。

    // 相机参数
    float fov = 90.0f;
	float aspect = (float)imageWidth / imageHeight;//计算图像的宽高比，得到aspect值。这个值用于在计算射线方向时调整x坐标，使得图像不会因为宽高比的不同而变形。就是单位像素
	float scale = std::tan(fov * 0.5f * PI / 180.0f);//计算视场角的一半的正切值，得到scale值。这个值用于在计算射线方向时调整x和y坐标，使得图像具有正确的透视效果。scale值越大，视场角越宽，图像中的物体看起来越小；scale值越小，视场角越窄，图像中的物体看起来越大。

    int hitCount = 0;  // 统计击中次数
	// 渲染循环，遍历每个像素，计算射线与场景中物体的交点，并根据光照模型计算颜色。外层循环遍历图像的高度（j），内层循环遍历图像的宽度（i）。对于每个像素，计算从相机位置发出的射线方向，并检查该射线是否与场景中的任何物体相交。如果相交，计算交点的颜色并存储在pixels向量中。同时统计击中次数，以便在渲染完成后输出相关统计信息。
    for (int j = 0; j < imageHeight; ++j) {
        for (int i = 0; i < imageWidth; ++i) {
            // 计算射线方向（相机空间）
			float x = (2.0f * (i + 0.5f) / imageWidth - 1.0f) * aspect * scale;//计算射线在x轴方向上的坐标。这个计算将像素坐标(i, j)转换为相机空间中的坐标。首先，将像素坐标(i, j)转换为[0, 1]范围内的值，通过(i + 0.5f) / imageWidth和(j + 0.5f) / imageHeight实现。然后，将x坐标调整到[-1, 1]范围内，通过乘以2.0f并减去1.0f实现。最后，根据宽高比aspect和视场角scale调整x坐标，使得图像具有正确的透视效果。
			float y = (1.0f - 2.0f * (j + 0.5f) / imageHeight) * scale;//计算射线在y轴方向上的坐标。这个计算将像素坐标(i, j)转换为相机空间中的坐标。首先，将像素坐标(i, j)转换为[0, 1]范围内的值，通过(i + 0.5f) / imageWidth和(j + 0.5f) / imageHeight实现。然后，将y坐标调整到[-1, 1]范围内，通过乘以2.0f并减去1.0f实现。最后，根据视场角scale调整y坐标，使得图像具有正确的透视效果。
            Vec3 direction(x, y, -1.0f);
            direction = direction.normalize();

            Ray primRay{ eyePosition, direction };

            Point pHit;
            float minDist = INF;
            Sphere* hitObject = nullptr;

            for (auto& obj : objects) {
                Point hit;
                float t;
                if (obj.intersect(primRay, hit, t)) {
                    if (t > 0 && t < minDist) {
                        minDist = t;
                        pHit = hit;
                        hitObject = &obj;
                    }
                }
            }

            Color pixelColor(0, 0, 0);
            if (hitObject != nullptr) {
                hitCount++;

                // 计算法线
				Vec3 normal = (pHit - hitObject->center).normalize();//计算交点处的法线向量。这个法线向量是通过将交点位置pHit与球体中心位置hitObject->center之间的向量进行归一化得到的。法线向量用于后续的光照计算，表示交点处表面的朝向。

                // 光源方向
				Vec3 lightDir = lightPosition - pHit;//计算从交点pHit指向光源lightPosition的向量lightDir。这个向量表示光线从交点到光源的方向，用于后续的光照计算。通过将光源位置lightPosition减去交点位置pHit得到这个向量。
                float lightDist = lightDir.length();//计算光线从交点到光源的距离lightDist。这个距离用于在阴影检测中判断光线是否被其他物体阻挡。
                lightDir = lightDir.normalize();//将光线方向向量lightDir归一化，使其长度为1。归一化后的向量用于后续的光照计算，确保光照强度与距离无关。

                // 阴影检测
                Ray shadowRay{ pHit + normal * 0.001f, lightDir };//创建一个从交点pHit出发，方向为lightDir的阴影射线shadowRay。为了避免自相交，将射线起点沿法线方向偏移一个很小的距离（0.001f）。
                bool isInShadow = false;

                for (auto& obj : objects) {
                    if (&obj != hitObject) {
                        Point shadowHit;
                        float t;
                        if (obj.intersect(shadowRay, shadowHit, t)) {
                            if (t > 0 && t < lightDist) {
                                isInShadow = true;
                                break;
                            }
                        }
                    }
                }

                // 漫反射光照
				float diffuse = std::max(0.0f, normal.dot(lightDir));//计算漫反射光照强度diffuse。这个值是通过计算法线向量normal与光线方向向量lightDir的点积来得到的。点积的结果表示了法线与光线方向之间的夹角关系，进而影响了光照强度。通过std::max(0.0f, normal.dot(lightDir))确保漫反射强度不会为负值，即当光线与表面背向时，漫反射强度为0。
                
                if (!isInShadow) {
                    // 环境光 + 漫反射
                    float ambient = 0.2f;
                    float brightness = ambient + diffuse * lightBrightness;
                    pixelColor = hitObject->color * brightness;
                }
                else {
                    // 只在阴影中保留环境光
                    pixelColor = hitObject->color * 0.2f;
                }
            }

            pixels[j][i] = pixelColor;
        }

        // 显示进度
        if (j % 100 == 0) {
            std::cout << "Progress: " << (j * 100 / imageHeight) << "%" << std::endl;
        }
    }

    std::cout << "Hit count: " << hitCount << " / " << imageWidth * imageHeight << std::endl;
    std::cout << "Hit percentage: " << (100.0f * hitCount / (imageWidth * imageHeight)) << "%" << std::endl;

    // 输出到文件
    std::ofstream file("output.ppm");
    file << "P3\n" << imageWidth << " " << imageHeight << "\n255\n";
    for (int j = 0; j < imageHeight; ++j) {
        for (int i = 0; i < imageWidth; ++i) {
            int r = std::min(255, (int)(pixels[j][i].x * 255));
            int g = std::min(255, (int)(pixels[j][i].y * 255));
            int b = std::min(255, (int)(pixels[j][i].z * 255));
            file << r << " " << g << " " << b << "\n";
        }
    }
    file.close();
    std::cout << "Done! Image saved to output.ppm" << std::endl;

    return 0;
}