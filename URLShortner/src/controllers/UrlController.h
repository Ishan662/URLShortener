#pragma once

#include "services/UrlService.h"
#include "crow.h"


class UrlController
{
private:

    UrlService& service;


public:

    UrlController(UrlService& service);


    void registerRoutes(crow::SimpleApp& app);
};