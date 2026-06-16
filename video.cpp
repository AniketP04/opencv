#include <opencv2/opencv.hpp>
#include <iostream>

using namespace std;
using namespace cv;

int main() {
	VideoCapture cap("opencv_vidoe.mp4");

	// Reading video from a webcam
	VideoCapture vid_capture(0);

	// if not success, exit the program
	if (cap.isOpened() == false) {
		cout << "Cannot open the video file" << endl;
		cin.get();
		return -1;
	}
	else
	{
		// Obtain fps and frame count by get() method and print
		// You can replace 5 with CAP_PROP_FPS as well, they are enumerations
		int fps = cap.get(5);
		cout << "Frames per second :" << fps;

		// Obtain frame_count using opencv built in frame count reading method
		// You can replace 7 with CAP_PROP_FRAME_COUNT as well, they are enumerations
		int frame_count = cap.get(7);
		cout << "  Frame count :" << frame_count;


		// Obtain frame size information using get() method
		int frame_width = static_cast<int>(vid_capture.get(3));
		int frame_height = static_cast<int>(vid_capture.get(4));
		Size frame_size(frame_width, frame_height);
		int frame_per_sec= 20;


		// AVI : VideoWriter::fourcc('M', 'J', 'P', 'G')
		// MP4 : VideoWriter::fourcc(*'XVID)
		VideoWriter output("output.avi", VideoWriter::fourcc('M', 'J', 'P', 'G'), frame_per_sec, frame_size);
	}

	String window_name = "My First Video";

	namedWindow(window_name, WINDOW_NORMAL); //create a window

	while (true)
	{
		Mat frame;
		bool bSuccess = cap.read(frame); // read a new frame from video 

		//Breaking the while loop at the end of the video
		if (bSuccess == false)
		{
			cout << "Found the end of the video" << endl;
			break;
		}

		//show the frame in the created window
		imshow(window_name, frame);

		//wait for for 10 ms until any key is pressed.  
		//If the 'Esc' key is pressed, break the while loop.
		//If the any other key is pressed, continue the loop 
		//If any key is not pressed withing 10 ms, continue the loop
		if (waitKey(10) == 27)
		{
			cout << "Esc key is pressed by user. Stoppig the video" << endl;
			break;
		}
	}

	// Release the video capture object
	cap.release();
	destroyAllWindows();
	return 0;

}