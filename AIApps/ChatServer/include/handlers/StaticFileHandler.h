#include "../../../../HttpServer/include/router/RouterHandler.h"
#include "../../../../HttpServer/include/utils/FileUtil.h"
#include "../ChatServer.h"
#include <string>
#include <unordered_map>

class StaticFileHandler : public http::router::RouterHandler
{
public:
    explicit StaticFileHandler(const std::string& resourceRoot)
        : resourceRoot_(resourceRoot) {}

    void handle(const http::HttpRequest& req, http::HttpResponse* resp) override
    {
        std::string reqPath = req.path(); // e.g. /assets/css/main.css

        // 拼接本地路径
        std::string filePath = resourceRoot_ + reqPath;

        FileUtil fileUtil(filePath);
        if (!fileUtil.isValid())
        {
            resp->setStatusLine(req.getVersion(), http::HttpResponse::k404NotFound, "Not Found");
            resp->setContentType("text/plain");
            std::string body = "404 Not Found: " + reqPath;
            resp->setContentLength(body.size());
            resp->setBody(body);
            return;
        }

        std::vector<char> buffer(fileUtil.size());
        fileUtil.readFile(buffer);
        std::string content(buffer.data(), buffer.size());

        resp->setStatusLine(req.getVersion(), http::HttpResponse::k200Ok, "OK");
        resp->setCloseConnection(false);
        resp->setContentType(getContentType(reqPath));
        resp->setContentLength(content.size());
        resp->setBody(content);
    }

private:
    std::string getContentType(const std::string& path)
    {
        static const std::unordered_map<std::string, std::string> mimeTypes = {
            {".html", "text/html"},
            {".css",  "text/css"},
            {".js",   "application/javascript"},
            {".json", "application/json"},
            {".png",  "image/png"},
            {".jpg",  "image/jpeg"},
            {".jpeg", "image/jpeg"},
            {".gif",  "image/gif"},
            {".svg",  "image/svg+xml"},
            {".ico",  "image/x-icon"},
            {".ttf",  "font/ttf"},
            {".woff", "font/woff"},
            {".woff2","font/woff2"},
            {".eot",  "application/vnd.ms-fontobject"},
            {".txt",  "text/plain"},
        };

        auto dot = path.rfind('.');
        if (dot != std::string::npos)
        {
            std::string ext = path.substr(dot);
            auto it = mimeTypes.find(ext);
            if (it != mimeTypes.end())
                return it->second;
        }
        return "application/octet-stream";
    }

    std::string resourceRoot_; // e.g. "../AIApps/ChatServer/resource/Portal"
};