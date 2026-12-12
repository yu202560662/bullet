#include<iostream>
#include<string>
#include<vector>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

// 定义参数结构体,给每张图片一份确定的合适的阀值,因为尝试过一套阀值很难做到5张图片的筛选
struct Parameter {
    string name;
    int hmin, smin, vmin;
    int hmax, smax, vmax;
    double area_min, area_max, circle_min;
    
};

static vector<Parameter> parameters = {
    {"1.jpg", 21, 39, 113,  32, 160, 219, 1500, 8200, 0.55},
    {"2.jpg", 18, 36,  79,  32, 184, 255,  100, 3000, 0.50},
    {"3.jpg", 18, 35,  99,  33, 164, 255,  100, 3000, 0.50},
    {"4.jpg", 22, 36,  80,  48, 168, 245,  100, 3000, 0.55},
    {"5.jpg", 18, 32, 100,  52, 130, 220,   40, 2000, 0.45},
};





// 图片预处理
Mat process_imgages(const Mat&pictures,const Parameter& p)
{
Mat hsv,imgbur,mask;
cvtColor(pictures,hsv,COLOR_BGR2HSV);
GaussianBlur(hsv,imgbur,Size(5,5),0,0);
inRange(hsv, Scalar(p.hmin, p.smin, p.vmin),Scalar(p.hmax, p.smax, p.vmax), mask);

return mask;

}


// 主函数
int main()

{

int hmin=19,smin=54,vmin=112,hmax=136,smax=210,vmax=203;


// 定义图片路径
string path1="/home/yun/opencv_bullet/picture/1.jpg";
string path2="/home/yun/opencv_bullet/picture/2.jpg";
string path3="/home/yun/opencv_bullet/picture/3.jpg";
string path4="/home/yun/opencv_bullet/picture/4.jpg";
string path5="/home/yun/opencv_bullet/picture/5.jpg";

// 将图片转换成矩阵储存
Mat img1=imread(path1);
Mat img2=imread(path2);
Mat img3=imread(path3);
Mat img4=imread(path4);
Mat img5=imread(path5);

// 第一张图片和其他图片的像素尺寸不同要先统一
vector<Mat>pictures={img1,img2,img3,img4,img5};
Mat rotated,resized;
rotate(pictures[0],rotated,ROTATE_90_CLOCKWISE);
resize(rotated,resized,Size(1280,720),0,0,INTER_AREA);
pictures[0]=resized;


for (int i=0;i<pictures.size();i++)
{

imshow("img"+to_string(i+1), process_imgages(pictures[i],parameters[i]));
waitKey(0);
}



return 0;
}