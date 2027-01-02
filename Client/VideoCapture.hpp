#include <opencv2/videoio.hpp>
#pragma once

/**
 * VideoCapture portion of the client side.
 *
 * This should open a video stream, or take a existing video file as input for a video stream.
 * Uses openCV for video handling, and compressing data using H.264
 *
 * Later will send or stream the video data over to the server side.
 *
 * @author Umanga Bajgai
 *
 * @version 1.0
 */
class VideoCapture
{

    /**
     * Constructor for video streaming.
     *
     * @pre have a default camera accessible.
     *
     * @param stream_url is the path to the video stream.
     * @param captureRate is the capture rate to the video.
     * @param videoDevice is the capture device used for capturing video.
     *
     * @return a videoCapture object
     */
    VideoCapture(std::string stream_url, int captureRate, int captureDevice);

    /**
     * Contructor using video file input.
     *
     * @pre The video file location should exist.
     * @pre Video file format is {find the actual formats}.
     *
     * @param video_path is the path to the video file.
     * @param captureRate is the capture rate to the video.
     *
     * @return a VideoCapture object that takes in a video.
     */
    VideoCapture(std::string video_path, int captureRate);

    ~VideoCapture() = default;
};