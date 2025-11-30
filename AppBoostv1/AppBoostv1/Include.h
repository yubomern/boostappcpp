#pragma once 
#include <boost/beast/core.hpp>

#include <boost/beast/http.hpp>

#include <boost/beast/version.hpp>

#include <boost/asio/dispatch.hpp>

#include <boost/asio/strand.hpp>

#include <boost/config.hpp>

#include <iostream>

#include <memory>

#include <string>



namespace beast = boost::beast;         // from <boost/beast.hpp>

namespace http = beast::http;           // from <boost/beast/http.hpp>

namespace net = boost::asio;            // from <boost/asio.hpp>

using tcp = boost::asio::ip::tcp;       // from <boost/asio/ip/tcp.hpp>



// This function produces an HTTP response for the given request.

void handle_request(

    http::request<http::string_body>&& req,

    http::response<http::string_body>& res)

{

    res.version(req.version());

    res.keep_alive(req.keep_alive());



    if (req.method() != http::verb::get && req.method() != http::verb::head)

    {

        res.result(http::status::bad_request);

        res.set(http::field::content_type, "text/plain");

        res.body() = "Unsupported HTTP method";

        return;

    }



    if (req.target() == "/")

    {

        res.result(http::status::ok);

        res.set(http::field::content_type, "text/html");

        res.body() = "<html><body><h1>Welcome to the Home Page!</h1></body></html>";

    }

    else if (req.target() == "/about")

    {

        res.result(http::status::ok);

        res.set(http::field::content_type, "text/html");

        res.body() = "<html><body><h1>About Us</h1><p>This is the about page.</p></body></html>";

    }

    else

    {

        res.result(http::status::not_found);

        res.set(http::field::content_type, "text/plain");

        res.body() = "The resource '" + std::string(req.target()) + "' was not found.";

    }



    res.prepare_payload();

}



// Handles an HTTP server connection

class http_session : public std::enable_shared_from_this<http_session>

{

    tcp::socket socket_;

    beast::flat_buffer buffer_;

    http::request<http::string_body> req_;

    http::response<http::string_body> res_;



public:

    http_session(tcp::socket socket)

        : socket_(std::move(socket))

    {
    }



    void run()

    {

        net::dispatch(socket_.get_executor(),

            beast::bind_front_handler(

                &http_session::do_read,

                shared_from_this()));

    }



    void do_read()

    {

        req_ = {}; // Clear previous request

        http::async_read(socket_, buffer_, req_,

            beast::bind_front_handler(

                &http_session::on_read,

                shared_from_this()));

    }



    void on_read(beast::error_code ec, std::size_t bytes_transferred)

    {

        boost::ignore_unused(bytes_transferred);



        if (ec == http::error::end_of_stream)

            return do_close();



        if (ec)

            return fail(ec, "read");



        handle_request(std::move(req_), res_);



        http::async_write(socket_, res_,

            beast::bind_front_handler(

                &http_session::on_write,

                shared_from_this()));

    }



    void on_write(beast::error_code ec, std::size_t bytes_transferred)

    {

        boost::ignore_unused(bytes_transferred);



        if (ec)

            return fail(ec, "write");



        if (res_.keep_alive())

        {

            return do_read();

        }



        do_close();

    }



    void do_close()

    {

        beast::error_code ec;

        socket_.shutdown(tcp::socket::shutdown_send, ec);

    }



    void fail(beast::error_code ec, char const* what)

    {

        std::cerr << what << ": " << ec.message() << "\n";

    }

};



// Accepts incoming connections and launches the sessions

class http_server :public std::enable_shared_from_this<http_server>

{

    net::io_context& ioc_;

    tcp::acceptor acceptor_;



public:

    http_server(net::io_context& ioc, tcp::endpoint endpoint)

        : ioc_(ioc)

        , acceptor_(net::make_strand(ioc))

    {

        beast::error_code ec;



        acceptor_.open(endpoint.protocol(), ec);

        if (ec)

        {

            fail(ec, "open");

            return;

        }



        acceptor_.set_option(net::socket_base::reuse_address(true), ec);

        if (ec)

        {

            fail(ec, "set_option");

            return;

        }



        acceptor_.bind(endpoint, ec);

        if (ec)

        {

            fail(ec, "bind");

            return;

        }



        acceptor_.listen(net::socket_base::max_listen_connections, ec);

        if (ec)

        {

            fail(ec, "listen");

            return;

        }

    }



    void run()

    {

        do_accept();

    }



private:

    void do_accept()

    {

        acceptor_.async_accept(

            net::make_strand(ioc_),

            beast::bind_front_handler(

                &http_server::on_accept,

                shared_from_this()));

    }



    void on_accept(beast::error_code ec, tcp::socket socket)

    {

        if (ec)

        {

            fail(ec, "accept");

        }

        else

        {

            std::make_shared<http_session>(std::move(socket))->run();

        }



        do_accept();

    }



    void fail(beast::error_code ec, char const* what)

    {

        std::cerr << what << ": " << ec.message() << "\n";

    }

};



void  mainrun()

{

    auto const address = net::ip::make_address("0.0.0.0");

    auto const port = static_cast<unsigned short>(8089);

    auto const threads = std::max<int>(1, std::thread::hardware_concurrency());



    net::io_context ioc{ threads };


    
    std::make_shared<http_server>(ioc, tcp::endpoint{ address, port })->run();
    std::cout << "server  run " << port << std::endl;
  



    std::vector<std::thread> v;

    v.reserve(threads - 1);

    for (auto i = threads - 1; i > 0; --i)

        v.emplace_back(

            [&ioc]

            {

                ioc.run();

            });

    ioc.run();



    for (auto& t : v)

        t.join();



    std::cout << 0 << std::endl;

}