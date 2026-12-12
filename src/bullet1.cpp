#include<iostream>
#include<string>
#include<vector>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

// 图片预处理
Mat process_imgages(const Mat&pictures)
{
Mat imghsv,imgbur,imgcanny;
cvtColor(pictures,imghsv,COLOR_BGR2GRAY);
GaussianBlur(imghsv,imgbur,Size(5,5),0,0);
Canny(imgbur,imgcanny,50,150);
imshow("img",imgcanny);
waitKey(0);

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
process_imgages(pictures[i]);
}



return 0;
}