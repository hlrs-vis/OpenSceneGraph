//
// server.cpp
// ~~~~~~~~~~
//
// Copyright (c) 2003-2011 Christopher M. Kohlhoff (chris at kohlhoff dot com)
//
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
//

#include "server.hpp"
#include <boost/bind/bind.hpp>
using namespace boost::placeholders;
#include <boost/asio.hpp>
namespace asio = boost::asio;

#if BOOST_VERSION >= 107000
#define GET_IO_SERVICE(s) ((asio::io_context&)(s).get_executor().context())
#else
#define GET_IO_SERVICE(s) ((s).get_io_service())
#endif

namespace http {
namespace server {

server::server(const std::string& address, const std::string& port,
    const std::string& doc_root, std::size_t io_service_pool_size)
  : io_service_pool_(io_service_pool_size),
    acceptor_(io_service_pool_.get_io_service()),
    new_connection_(new connection(
          io_service_pool_.get_io_service(), request_handler_)),
    request_handler_(doc_root)
{
  // Open the acceptor with the option to reuse the address (i.e. SO_REUSEADDR).
  asio::ip::tcp::resolver resolver(GET_IO_SERVICE(acceptor_));
  asio::ip::tcp::resolver::query query(address, port);
  asio::ip::tcp::endpoint endpoint = *resolver.resolve(query);
  acceptor_.open(endpoint.protocol());
  acceptor_.set_option(asio::ip::tcp::acceptor::reuse_address(true));
  acceptor_.bind(endpoint);
  acceptor_.listen();
  acceptor_.async_accept(new_connection_->socket(),
      boost::bind(&server::handle_accept, this,
        _1));
}

void server::run()
{
  OSG_INFO << "RestHttpDevice :: server::run" << std::endl;
  io_service_pool_.run();
}

void server::stop()
{
  OSG_INFO << "RestHttpDevice :: server::stop" << std::endl;
  io_service_pool_.stop();
}

void server::handle_accept(const boost::system::error_code& e)
{
  if (!e)
  {
    OSG_DEBUG << "RestHttpDevice :: server::handle_accept" << std::endl;
    new_connection_->start();
    new_connection_.reset(new connection(
          io_service_pool_.get_io_service(), request_handler_));
    acceptor_.async_accept(new_connection_->socket(),
        boost::bind(&server::handle_accept, this,
          _1));
  }
  else
  {
    OSG_WARN << "RestHttpDevice :: server::handle_accept error: " << e.message() << std::endl;
  }
}

} // namespace server
} // namespace http
