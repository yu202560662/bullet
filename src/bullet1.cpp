#include<iostream>
#include<string>
#include<vector>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

// 参数结构体
struct Parameter {
    string name;
    int hmin, smin, vmin;
    int hmax, smax, vmax;
    int minR, maxR;        
    int param2;         
    int minDist;           
    double colorRatio; ;       
};

// 参数列表
static vector<Parameter> parameters = {
    {"1.jpg", 21, 39, 113,  32, 160, 219, 25, 45, 25, 20, 0.5},
    {"2.jpg", 18, 36,  79,  32, 184, 255, 12, 26, 25, 35, 0.5},
    {"3.jpg", 18, 35,  99,  33, 164, 255, 12, 24, 20, 25, 0.5},
    {"4.jpg", 22, 36,  80,  36, 168, 245, 12, 28, 18, 20, 0.9},
    {"5.jpg", 18, 32, 100,  52, 130, 220, 12, 24, 14, 18, 0.5},
};


// 预处理
Mat process_imgages(const Mat& img, const Parameter& p)
{
    Mat hsv, mask;
    cvtColor(img, hsv, COLOR_BGR2HSV);
    inRange(hsv, Scalar(p.hmin, p.smin, p.vmin),
                 Scalar(p.hmax, p.smax, p.vmax), mask);
    return mask;
}

// 采用霍夫圆检测
Mat filter_coutours(const Mat& img, const Mat& mask, const Parameter& p, int& n)
{
    // 预处理
    Mat gray;
    cvtColor(img, gray, COLOR_BGR2GRAY);
    GaussianBlur(gray, gray, Size(5, 5), 0);

    // 霍夫圆检测
    vector<Vec3f> circles;
    HoughCircles(gray, circles, HOUGH_GRADIENT,1,p.minDist,100,p.param2,           
                 p.minR, p.maxR);    

    // 筛选小球
    Mat out = img.clone();
    n = 0;
    for (size_t i = 0; i < circles.size(); i++) {
        int x = (int)circles[i][0];
        int y = (int)circles[i][1];
        int r = (int)circles[i][2];

        
        int x0 = max(0, x - r / 2);
        int y0 = max(0, y - r / 2);
        int x1 = min(img.cols, x + r / 2);
        int y1 = min(img.rows, y + r / 2);
        if (x1 <= x0 || y1 <= y0) continue;

        Mat patch = mask(Rect(x0, y0, x1 - x0, y1 - y0));
        double ratio = (double)countNonZero(patch) / patch.total();
        if (ratio < p.colorRatio) continue;      
        // 画圆
        circle(out, Point(x, y), r, Scalar(0, 0, 255), 2);
        n++;
    }
    return out;

}
// 主函数
int main()
{   
// 将5张待检图片打包储存
    string path1 = "/home/yun/opencv_bullet/picture/1.jpg";
    string path2 = "/home/yun/opencv_bullet/picture/2.jpg";
    string path3 = "/home/yun/opencv_bullet/picture/3.jpg";
    string path4 = "/home/yun/opencv_bullet/picture/4.jpg";
    string path5 = "/home/yun/opencv_bullet/picture/5.jpg";

    Mat img1 = imread(path1);
    Mat img2 = imread(path2);
    Mat img3 = imread(path3);
    Mat img4 = imread(path4);
    Mat img5 = imread(path5);

    vector<Mat> pictures = {img1, img2, img3, img4, img5};

    // 第一张图片的像素尺寸太大,先和其他图片统一尺寸
    Mat rotated, resized;
    rotate(pictures[0], rotated, ROTATE_90_CLOCKWISE);
    resize(rotated, resized, Size(1280, 720), 0, 0, INTER_AREA);
    pictures[0] = resized;

    // 展示和保存检测后的图片
    for (int i = 0; i < (int)pictures.size(); i++)
    {   
        // 展示
        Mat mask = process_imgages(pictures[i], parameters[i]);
        int n = 0;
        Mat out = filter_coutours(pictures[i], mask,parameters[i], n);

        cout << parameters[i].name << " 检出 " << n << " 个" << endl;
        string text="count:"+to_string(n);
        putText(out,text,Point(1,20),FONT_HERSHEY_SIMPLEX,1.0,Scalar(0, 0, 255), 2);
        imshow("img" + to_string(i + 1), out);
            // 保存
        imwrite("/home/yun/opencv_bullet/output/"+ to_string(i + 1)+".jpg",out);
        waitKey(0);
    }
    return 0;
}