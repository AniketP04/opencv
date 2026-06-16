#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {

	/*
		imread(filename, flags)

		- flags --> how the image should be represented

			cv2.IMREAD_UNCHANGED  or -1
			cv2.IMREAD_GRAYSCALE  or 0
			cv2.IMREAD_COLOR  or 1	

		- The default value for flags is 1,
	*/

	Mat image = imread("cat.jpg", 0);

	if (image.empty()){
	cout << "Could not open or find the image" << endl;

	// wait for any key press from user
	cin.get();												
	return -1;
	}

	imwrite("cat_greyscale.jpg", image);

	String windowName = "Greyscale image of the Cat";

	// create a window
	namedWindow(windowName, WINDOW_AUTOSIZE);								
	imshow(windowName, image);

	// wait for any keystroke in the window
	waitKey(0);												
	destroyWindow(windowName);		
	return 0;
}