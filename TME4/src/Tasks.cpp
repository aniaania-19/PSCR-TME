#include "Tasks.h"
#include "util/ImageUtils.h"
#include "util/thread_timer.h"
#include <thread>
#include <sstream>

namespace pr {
void treatImage(FileQueue& fileQueue, const std::filesystem::path& outputFolder) {
    pr::thread_timer timer;
    while (true) {
        std::filesystem::path file = fileQueue.pop();
        if (file == FILE_POISON) break;
        QImage original = loadImage(file);
        if (!original.isNull()) {
            QImage resized = resizeImage(original);
            saveImage(resized, outputFolder / file.filename());
        }
    }
    std::stringstream ss;
    ss << "Thread " << std::this_thread::get_id() << " (treatImage): " << timer << " ms CPU\n";
    std::cout << ss.str();
}

void reader(FileQueue& fileQueue, ImageTaskQueue& imageQueue) {
    pr::thread_timer timer;
    while(true){
    pr::path p=fileQueue.pop();
    if(p==FILE_POISON){
        break;
    }
    QImage image=loadImage(p);
    if(image==NULL){
        continue;
    }
    else{
        TaskData* ptr=new TaskData{image,p};
        imageQueue.push(ptr)
    }}
    std::stringstream ss;
    ss << "Thread " << std::this_thread::get_id() << " (reader): " << timer << " ms CPU\n";
    std::cout << ss.str();
}

void resizer(ImageTaskQueue& imageQueue, ImageTaskQueue& resizedQueue) {
    pr::thread_timer timer;
    TaskData*  t=imageQueue.pop();
    if(t==TASK_POISON) break;
    t->image=resizeImage(t->image);
    resizedQueue.push(t);
    ss << "Thread " << std::this_thread::get_id() << " (resizer): " << timer << " ms CPU\n";
    std::cout << ss.str();
}

void saver(ImageTaskQueue& resizedQueue, const std::filesystem::path& outputFolder) {
    pr::thread_timer timer;
    // Q4 : compléter la boucle de cette étape.
    (void)resizedQueue;
    (void)outputFolder;
    std::stringstream ss;
    ss << "Thread " << std::this_thread::get_id() << " (saver): " << timer << " ms CPU\n";
    std::cout << ss.str();
}

} // namespace pr
