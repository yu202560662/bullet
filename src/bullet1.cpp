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
    double area_min, area_max;
    double ratio;       
};

static vector<Parameter> parameters = {
    {"1.jpg", 21, 39, 113,  32, 160, 219, 300, 4500, 0.44},
    {"2.jpg", 18, 36,  79,  32, 184, 255, 300, 3000, 0.36},
    {"3.jpg", 18, 35,  99,  33, 164, 255, 300, 3000, 0.29},
    {"4.jpg", 22, 36,  80,  48, 168, 245, 300, 3000, 0.50},
    {"5.jpg", 18, 32, 100,  52, 130, 220, 300, 2000, 0.22},
};

// 图片预处理
Mat process_imgages(const Mat& pictures, const Parameter& p)
{
    Mat hsv, mask;
    cvtColor(pictures, hsv, COLOR_BGR2HSV);
    GaussianBlur(hsv, hsv, Size(5, 5), 0, 0);
    inRange(hsv, Scalar(p.hmin, p.smin, p.vmin),
                 Scalar(p.hmax, p.smax, p.vmax), mask);
    Mat kernel=getStructuringElement(MORPH_ELLIPSE,Size(5,5));
    erode(mask,mask,kernel,Point(-1,-1),2);
    dilate(mask,mask,kernel,Point(-1,-1),2);
    return mask;
}

// 分水岭算法
Mat split_watershed(const Mat& mask, double ratio)
{
    Mat dist;
    distanceTransform(mask, dist, DIST_L2, 5);
    normalize(dist, dist, 0, 1.0, NORM_MINMAX);

    Mat sure_fg;
    threshold(dist, sure_fg, ratio, 1.0, THRESH_BINARY);
    sure_fg.convertTo(sure_fg, CV_8UC1, 255);

    Mat markers;
    connectedComponents(sure_fg, markers);
    markers = markers + 1;
    markers.setTo(0, mask - sure_fg == 255);

    Mat bgr;
    cvtColor(mask, bgr, COLOR_GRAY2BGR);
    watershed(bgr, markers);

    return markers;
}

// 筛选轮廓
Mat filter_coutours(const Mat& mask, const Parameter& p, const Mat& input, int& n)
{
    Mat out = input.clone();

    Mat markers = split_watershed(mask, p.ratio); 

    double maxLab;
    minMaxLoc(markers, nullptr, &maxLab);

    n = 0;
    for (int lab = 2; lab <= (int)maxLab; lab++) {
        Mat one = (markers == lab);

        vector<vector<Point>> contours;
        findContours(one, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
        if (contours.empty()) continue;

        double area = contourArea(contours[0]);
        if (area < p.area_min || area > p.area_max) continue;

        drawContours(out, contours, 0, Scalar(0, 0, 255), 2);
        n++;
    }

   
    return out;
}

// 主函数
int main()
{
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

    Mat rotated, resized;
    rotate(pictures[0], rotated, ROTATE_90_CLOCKWISE);
    resize(rotated, resized, Size(1280, 720), 0, 0, INTER_AREA);
    pictures[0] = resized;

    for (int i = 0; i < (int)pictures.size(); i++)
    {
        Mat mask = process_imgages(pictures[i], parameters[i]);
        int n = 0;
        Mat out = filter_coutours(mask, parameters[i], pictures[i], n);

        cout << parameters[i].name << " 检出 " << n << " 个" << endl;
        imshow("img" + to_string(i + 1), out);
        waitKey(0);
    }
    return 0;
}