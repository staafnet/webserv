#!/usr/bin/env ruby

puts "Content-Type: text/html"
puts ""

method = ENV['REQUEST_METHOD'] || 'NONE'
query = ENV['QUERY_STRING'] || 'NONE'

puts "<html><body>"
puts "<h1>Ruby CGI Test</h1>"
puts "<p>Method: #{method}</p>"
puts "<p>Query: #{query}</p>"
puts "<p>Ruby Version: #{RUBY_VERSION}</p>"
puts "</body></html>"
