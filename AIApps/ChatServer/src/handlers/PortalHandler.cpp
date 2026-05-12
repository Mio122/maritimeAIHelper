#include "../include/handlers/PortalHandler.h"
#include <muduo/base/Logging.h>

void PortalHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    LOG_INFO << "=== PortalHandler HIT ===";
    
    std::string reqFile;
    // 路径一定要核对正确，相对于可执行文件的位置
    reqFile.append("../AIApps/ChatServer/resource/Portal/index.html");
    
    FileUtil fileOperater(reqFile);
    if (!fileOperater.isValid())
    {
        LOG_WARN << reqFile << " not exist";
        // 这里可以模仿你的逻辑，如果找不到就返回默认文件
        fileOperater.resetDefaultFile(); 
    }

    std::vector<char> buffer(fileOperater.size());
    fileOperater.readFile(buffer); 
    std::string bufStr = std::string(buffer.data(), buffer.size());

    // 严格对齐 ChatEntryHandler 的返回逻辑
    resp->setStatusLine(req.getVersion(), http::HttpResponse::k200Ok, "OK");
    resp->setCloseConnection(false); // 改为 false，保持长连接
    resp->setContentType("text/html");
    resp->setContentLength(bufStr.size());
    resp->setBody(bufStr);
}