#include "../include/handlers/ContactHandler.h"
#include "../include/ChatServer.h"
#include <nlohmann/json.hpp>
#include <fstream>

using json = nlohmann::json;

void ContactHandler::handle(const http::HttpRequest& req, http::HttpResponse* resp)
{
    LOG_INFO << "[Contact] body = " << req.body();

    std::string res = "ok";

    resp->setStatusLine(req.getVersion(), http::HttpResponse::k200Ok, "OK");
    resp->setCloseConnection(false);
    resp->setContentType("text/plain");
    resp->setContentLength(res.size());
    resp->setBody(res);
}