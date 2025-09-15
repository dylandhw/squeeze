#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/imgutils.h>
#include <libswscale/swscale.h>
#include <libjpeg/jpeglib.h>

int main(){
    char* input = "dog.mp4"
    char* output = "compressed_dog.mp4"

    init_ffmpeg();

    AVFormatContext* fmt_ctx = open_video(input);

    int video_stream_index = find_video_stream(fmt_ctx);

    AVCodecContext* dec_ctx = open_decoder(fmt_ctx, video_stream_index);

    AVFrame* frame = allocate_frame();
    AVPacket* packet = allocate_packet();

    while(read_packet(fmt_ctx, packet)){
        if(packet.belongs_to_vdeo_stream(video_stream_index)) {
            decode_packet(dec_ctx, packet, frame);

            AVFrame* rgb_frame = convert_to_rgb(frame);

            compress_frame_to_jpeg(rgb_frame, "temp_frame.jpg");

            add_frame_to_output_video("temp_frame.jpg");
        }
        free_packet(packet);
    }

    finalize_output_video(output_video);

    cleanup(fmt_ctx, dec_ctx, frame, packet);

    return 0;
}