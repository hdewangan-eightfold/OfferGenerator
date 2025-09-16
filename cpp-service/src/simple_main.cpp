#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <thread>
#include <chrono>
#include <regex>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
    #include <arpa/inet.h>
#endif

class SimpleHttpServer {
private:
    int port_;
    int server_socket_;
    
    void replace_all(std::string& str, const std::string& from, const std::string& to) {
        size_t pos = 0;
        while ((pos = str.find(from, pos)) != std::string::npos) {
            str.replace(pos, from.length(), to);
            pos += to.length();
        }
    }
    
    std::string get_value(const std::map<std::string, std::string>& data, 
                         const std::string& key, const std::string& default_val) {
        auto it = data.find(key);
        return (it != data.end()) ? it->second : default_val;
    }
    
    std::string escape_json(const std::string& str) {
        std::string escaped = str;
        replace_all(escaped, "\\", "\\\\");
        replace_all(escaped, "\"", "\\\"");
        replace_all(escaped, "\n", "\\n");
        replace_all(escaped, "\r", "\\r");
        replace_all(escaped, "\t", "\\t");
        return escaped;
    }
    
    std::string create_http_response(const std::string& content_type, const std::string& body) {
        std::ostringstream response;
        response << "HTTP/1.1 200 OK\r\n";
        response << "Content-Type: " << content_type << "\r\n";
        response << "Content-Length: " << body.length() << "\r\n";
        response << "Connection: close\r\n";
        response << "Access-Control-Allow-Origin: *\r\n";
        response << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n";
        response << "Access-Control-Allow-Headers: Content-Type\r\n";
        response << "\r\n";
        response << body;
        return response.str();
    }
    
    std::string create_404_response() {
        std::string body = "{\"error\": \"Not Found\", \"message\": \"The requested endpoint does not exist\"}";
        
        std::ostringstream response;
        response << "HTTP/1.1 404 Not Found\r\n";
        response << "Content-Type: application/json\r\n";
        response << "Content-Length: " << body.length() << "\r\n";
        response << "Connection: close\r\n";
        response << "\r\n";
        response << body;
        return response.str();
    }
    
    std::string load_and_process_template(const std::string& template_name, const std::map<std::string, std::string>& data) {
        std::string template_path = "../templates/" + template_name;
        
        // Try to load the template file
        std::ifstream file(template_path);
        if (!file.is_open()) {
            // Fallback to simple template if file not found
            return generate_simple_template(data);
        }
        
        // Read the entire template file
        std::string html_template;
        std::string line;
        while (std::getline(file, line)) {
            html_template += line + "\n";
        }
        file.close();
        
        // Process template variables - convert Inja/Jinja2 syntax to simple placeholders and replace
        std::string processed_html = html_template;
        
        // Handle conditional logic for signing_bonus
        std::string signing_bonus = get_value(data, "signing_bonus", "");
        if (!signing_bonus.empty()) {
            // Replace conditional block with content
            replace_all(processed_html, "{% if signing_bonus %}", "");
            replace_all(processed_html, "{% endif %}", "");
        } else {
            // Remove the entire conditional block
            size_t start = processed_html.find("{% if signing_bonus %}");
            if (start != std::string::npos) {
                size_t end = processed_html.find("{% endif %}", start);
                if (end != std::string::npos) {
                    processed_html.erase(start, end - start + 11); // 11 is length of "{% endif %}"
                }
            }
        }
        
        // Handle conditional logic for reporting_manager
        std::string reporting_manager = get_value(data, "reporting_manager", "");
        if (!reporting_manager.empty()) {
            // Replace conditional block with content
            replace_all(processed_html, "{% if reporting_manager %}", "");
            replace_all(processed_html, "{% endif %}", "");
        } else {
            // Remove the entire conditional block
            size_t start = processed_html.find("{% if reporting_manager %}");
            if (start != std::string::npos) {
                size_t end = processed_html.find("{% endif %}", start);
                if (end != std::string::npos) {
                    processed_html.erase(start, end - start + 11); // 11 is length of "{% endif %}"
                }
            }
        }
        
        // Replace Inja template variables with actual values
        replace_all(processed_html, "{{ candidate_name }}", get_value(data, "candidate_name", "John Doe"));
        replace_all(processed_html, "{{ position }}", get_value(data, "position", "Software Engineer"));
        replace_all(processed_html, "{{ company_name }}", get_value(data, "company_name", "TechCorp Inc"));
        replace_all(processed_html, "{{ salary }}", get_value(data, "salary", "100000"));
        replace_all(processed_html, "{{ start_date }}", get_value(data, "start_date", "2024-01-01"));
        replace_all(processed_html, "{{ signing_bonus }}", signing_bonus);
        replace_all(processed_html, "{{ reporting_manager }}", reporting_manager);
        
        return processed_html;
    }
    
    std::string generate_simple_template(const std::map<std::string, std::string>& data) {
        std::string html = "<!DOCTYPE html>\n<html>\n<head>\n<title>Offer Letter - {{CANDIDATE_NAME}}</title>\n<style>\nbody { font-family: Arial, sans-serif; max-width: 800px; margin: 0 auto; padding: 20px; }\n.cpp-powered { position: absolute; top: 10px; right: 10px; background: #00599C; color: white; padding: 4px 8px; border-radius: 4px; font-size: 0.7em; }\n.header { text-align: center; margin-bottom: 30px; border-bottom: 2px solid #00599C; padding-bottom: 20px; }\n.highlight { background-color: yellow; font-weight: bold; padding: 2px; }\n</style>\n</head>\n<body>\n<div class=\"cpp-powered\">Native C++</div>\n<div class=\"header\">\n<h1>{{COMPANY_NAME}}</h1>\n<h2>Job Offer Letter</h2>\n</div>\n<p>Dear <span class=\"highlight\">{{CANDIDATE_NAME}}</span>,</p>\n<p>We are pleased to offer you the position of <span class=\"highlight\">{{POSITION}}</span> at {{COMPANY_NAME}}.</p>\n<h3>Position Details:</h3>\n<ul>\n<li><strong>Position:</strong> {{POSITION}}</li>\n<li><strong>Salary:</strong> ${{SALARY}}</li>\n<li><strong>Start Date:</strong> {{START_DATE}}</li>\n</ul>\n<p>This offer was generated using pure C++ with native sockets!</p>\n<p>Sincerely,<br>HR Department<br>{{COMPANY_NAME}}</p>\n</body>\n</html>";
        
        // Simple template replacement for fallback
        replace_all(html, "{{CANDIDATE_NAME}}", get_value(data, "candidate_name", "John Doe"));
        replace_all(html, "{{POSITION}}", get_value(data, "position", "Software Engineer"));
        replace_all(html, "{{COMPANY_NAME}}", get_value(data, "company_name", "TechCorp Inc"));
        replace_all(html, "{{SALARY}}", get_value(data, "salary", "100000"));
        replace_all(html, "{{START_DATE}}", get_value(data, "start_date", "2024-01-01"));
        
        return html;
    }
    
    std::string serve_generate_offer(const std::string& json_body) {
        // Simple JSON parsing
        std::map<std::string, std::string> data;
        
        // Extract values using simple string search
        size_t pos;
        std::string search_str;
        
        // Extract candidate_name
        search_str = "\"candidate_name\":\"";
        pos = json_body.find(search_str);
        if (pos != std::string::npos) {
            size_t start = pos + search_str.length();
            size_t end = json_body.find("\"", start);
            if (end != std::string::npos) {
                data["candidate_name"] = json_body.substr(start, end - start);
            }
        }
        
        // Extract position
        search_str = "\"position\":\"";
        pos = json_body.find(search_str);
        if (pos != std::string::npos) {
            size_t start = pos + search_str.length();
            size_t end = json_body.find("\"", start);
            if (end != std::string::npos) {
                data["position"] = json_body.substr(start, end - start);
            }
        }
        
        // Extract company_name
        search_str = "\"company_name\":\"";
        pos = json_body.find(search_str);
        if (pos != std::string::npos) {
            size_t start = pos + search_str.length();
            size_t end = json_body.find("\"", start);
            if (end != std::string::npos) {
                data["company_name"] = json_body.substr(start, end - start);
            }
        }
        
        // Extract salary
        search_str = "\"salary\":\"";
        pos = json_body.find(search_str);
        if (pos != std::string::npos) {
            size_t start = pos + search_str.length();
            size_t end = json_body.find("\"", start);
            if (end != std::string::npos) {
                data["salary"] = json_body.substr(start, end - start);
            }
        }
        
        // Extract start_date
        search_str = "\"start_date\":\"";
        pos = json_body.find(search_str);
        if (pos != std::string::npos) {
            size_t start = pos + search_str.length();
            size_t end = json_body.find("\"", start);
            if (end != std::string::npos) {
                data["start_date"] = json_body.substr(start, end - start);
            }
        }
        
        // Extract template_name
        search_str = "\"template_name\":\"";
        pos = json_body.find(search_str);
        if (pos != std::string::npos) {
            size_t start = pos + search_str.length();
            size_t end = json_body.find("\"", start);
            if (end != std::string::npos) {
                data["template_name"] = json_body.substr(start, end - start);
            }
        }
        
        // Get template name (default to standard if not provided)
        std::string template_name = get_value(data, "template_name", "standard_offer.html");
        
        // Generate offer letter HTML
        std::string offer_html = load_and_process_template(template_name, data);
        
        std::string response = "{\"success\": true, \"data\": {\"html\": \"" + escape_json(offer_html) + "\", \"template_name\": \"" + template_name + "\"}, \"message\": \"Offer generated with C++ using " + template_name + "\"}";
        
        return create_http_response("application/json", response);
    }
    
    std::string serve_health_check() {
        std::string json = "{\"status\": \"healthy\", \"service\": \"cpp-offer-generator\", \"version\": \"1.0.0\", \"framework\": \"Native C++ Sockets\"}";
        return create_http_response("application/json", json);
    }
    
    std::string serve_api_docs() {
        std::string json = "{\"title\": \"C++ Offer Letter Generator\", \"version\": \"1.0.0\", \"endpoints\": {\"GET /\": \"Web interface\", \"GET /health\": \"Health check\", \"POST /api/generate-offer\": \"Generate offer\"}}";
        return create_http_response("application/json", json);
    }
    
    std::string serve_templates_list() {
        std::string json = "{\"success\": true, \"data\": {\"templates\": ["
                          "{\"name\": \"standard_offer.html\", \"description\": \"Standard Professional Offer\"},"
                          "{\"name\": \"executive_offer.html\", \"description\": \"Executive Level Offer\"},"
                          "{\"name\": \"internship_offer.html\", \"description\": \"Student Internship Offer\"}"
                          "]}}";
        return create_http_response("application/json", json);
    }
    
    std::string serve_web_interface() {
        std::string html = "<!DOCTYPE html>\n<html lang=\"en\">\n<head>\n<meta charset=\"UTF-8\">\n<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n<title>Offer Letter Generator - Generate Offer Letter</title>\n<style>\n* { margin: 0; padding: 0; box-sizing: border-box; }\nbody { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); min-height: 100vh; padding: 20px; }\n.container { max-width: 800px; margin: 0 auto; background: white; border-radius: 12px; box-shadow: 0 8px 25px rgba(0,0,0,0.1); overflow: hidden; }\n.header { background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); color: white; padding: 30px; text-align: center; }\n.header h1 { font-size: 2.5em; margin-bottom: 10px; }\n.header p { font-size: 1.1em; opacity: 0.9; }\n.form-container { padding: 40px; }\n.template-selection { background: #f8f9fa; padding: 20px; border-radius: 8px; margin-bottom: 25px; }\n.template-selection h3 { color: #495057; margin-bottom: 15px; font-size: 1.2em; }\n.form-group { margin-bottom: 25px; }\n.form-group label { display: block; margin-bottom: 8px; font-weight: 600; color: #333; font-size: 1.05em; }\n.form-group label.required::after { content: ' *'; color: #e74c3c; }\n.form-group input, .form-group select { width: 100%; padding: 12px 15px; border: 2px solid #e1e8ed; border-radius: 8px; font-size: 1em; transition: border-color 0.3s ease; }\n.form-group input:focus, .form-group select:focus { outline: none; border-color: #667eea; box-shadow: 0 0 0 3px rgba(102, 126, 234, 0.1); }\n.buttons { display: flex; gap: 15px; justify-content: center; margin-top: 30px; flex-wrap: wrap; }\n.btn { padding: 12px 30px; border: none; border-radius: 8px; font-size: 1.1em; font-weight: 600; cursor: pointer; transition: all 0.3s ease; text-decoration: none; display: inline-block; text-align: center; }\n.btn-primary { background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); color: white; }\n.btn-primary:hover { transform: translateY(-2px); box-shadow: 0 5px 15px rgba(102, 126, 234, 0.4); }\n.btn-secondary { background: #6c757d; color: white; }\n.btn-secondary:hover { background: #545b62; transform: translateY(-2px); }\n.results { margin-top: 30px; padding: 20px; background: #f8f9fa; border-radius: 8px; border: 1px solid #dee2e6; display: none; }\n.offer-letter { background: white; padding: 30px; border: 1px solid #ddd; border-radius: 8px; margin-top: 20px; }\n.json-response { background: #f8f9fa; padding: 15px; border-radius: 5px; margin-top: 10px; font-family: monospace; font-size: 12px; max-height: 200px; overflow-y: auto; }\n@media (max-width: 768px) { .form-container { padding: 20px; } .buttons { flex-direction: column; align-items: center; } .btn { min-width: 200px; } }\n</style>\n</head>\n<body>\n<div class=\"container\">\n<div class=\"header\">\n<h1>Offer Letter Generator</h1>\n<p>Generate professional offer letters with customizable templates</p>\n</div>\n<div class=\"form-container\">\n<div class=\"template-selection\">\n<h3>Choose Template</h3>\n<div class=\"form-group\">\n<select id=\"template_name\" name=\"template_name\">\n<option value=\"standard_offer.html\">Standard Professional Offer</option>\n<option value=\"executive_offer.html\">Executive Level Offer</option>\n<option value=\"internship_offer.html\">Student Internship Offer</option>\n</select>\n</div>\n</div>\n<form id=\"offerForm\">\n<div class=\"form-group\">\n<label for=\"candidate_name\" class=\"required\">Candidate Name</label>\n<input type=\"text\" id=\"candidate_name\" name=\"candidate_name\" placeholder=\"Enter candidate name\" required>\n</div>\n<div class=\"form-group\">\n<label for=\"position\" class=\"required\">Position</label>\n<input type=\"text\" id=\"position\" name=\"position\" placeholder=\"Enter position\" required>\n</div>\n<div class=\"form-group\">\n<label for=\"company_name\" class=\"required\">Company Name</label>\n<input type=\"text\" id=\"company_name\" name=\"company_name\" placeholder=\"Enter company name\" required>\n</div>\n<div class=\"form-group\">\n<label for=\"salary\" class=\"required\">Annual Salary</label>\n<input type=\"number\" id=\"salary\" name=\"salary\" placeholder=\"Enter annual salary\" step=\"0.01\" required>\n</div>\n<div class=\"form-group\">\n<label for=\"start_date\" class=\"required\">Start Date</label>\n<input type=\"date\" id=\"start_date\" name=\"start_date\" required>\n</div>\n<div class=\"form-group\">\n<label for=\"signing_bonus\">Signing Bonus</label>\n<input type=\"number\" id=\"signing_bonus\" name=\"signing_bonus\" placeholder=\"Enter signing bonus\" step=\"0.01\">\n</div>\n<div class=\"form-group\">\n<label for=\"reporting_manager\">Reporting Manager</label>\n<input type=\"text\" id=\"reporting_manager\" name=\"reporting_manager\" placeholder=\"Enter reporting manager\">\n</div>\n<div class=\"buttons\">\n<button type=\"button\" onclick=\"generateOffer()\" class=\"btn btn-primary\">🎯 Generate Offer Letter</button>\n<button type=\"button\" onclick=\"testHealth()\" class=\"btn btn-secondary\">❤️ Health Check</button>\n<button type=\"button\" onclick=\"showApiResponse()\" class=\"btn btn-secondary\">📋 Show Raw JSON</button>\n</div>\n</form>\n<div id=\"results\" class=\"results\">\n<h3 id=\"resultsTitle\">Response:</h3>\n<div id=\"resultsContent\"></div>\n</div>\n</div>\n</div>\n<script>\nlet lastResponse = null;\nasync function generateOffer() {\nconst formData = new FormData(document.getElementById('offerForm'));\nconst data = Object.fromEntries(formData);\ndata.template_name = document.getElementById('template_name').value;\ntry {\nconst response = await fetch('/api/generate-offer', {\nmethod: 'POST',\nheaders: { 'Content-Type': 'application/json' },\nbody: JSON.stringify(data)\n});\nconst result = await response.text();\nlastResponse = result;\ntry {\nconst jsonResult = JSON.parse(result);\nif (jsonResult.success && jsonResult.data && jsonResult.data.html) {\nshowOfferLetter('Generated Offer Letter', jsonResult.data.html, jsonResult);\n} else {\nshowResults('Error', 'Invalid response format');\n}\n} catch (parseError) {\nshowResults('JSON Parse Error', result);\n}\n} catch (error) {\nshowResults('Network Error', error.message);\n}\n}\nasync function testHealth() {\ntry {\nconst response = await fetch('/health');\nconst result = await response.text();\nlastResponse = result;\ntry {\nconst jsonResult = JSON.parse(result);\nshowResults('Health Check', JSON.stringify(jsonResult, null, 2));\n} catch (parseError) {\nshowResults('Health Check', result);\n}\n} catch (error) {\nshowResults('Error', error.message);\n}\n}\nfunction showApiResponse() {\nif (lastResponse) {\nshowResults('Raw API Response', lastResponse);\n} else {\nshowResults('No Response', 'Generate an offer letter first to see the raw response');\n}\n}\nfunction showOfferLetter(title, htmlContent, metadata) {\ndocument.getElementById('results').style.display = 'block';\ndocument.getElementById('resultsTitle').textContent = title;\nconst content = `\n<div class=\"offer-letter\">\n${htmlContent}\n</div>\n<details>\n<summary>API Response Details</summary>\n<div class=\"json-response\">\nTemplate: ${metadata.data.template_name}<br>\nMessage: ${metadata.message}<br>\nFramework: Native C++ Sockets<br>\nGenerated: ${new Date().toLocaleString()}\n</div>\n</details>\n`;\ndocument.getElementById('resultsContent').innerHTML = content;\ndocument.getElementById('results').scrollIntoView({ behavior: 'smooth' });\n}\nfunction showResults(title, content) {\ndocument.getElementById('results').style.display = 'block';\ndocument.getElementById('resultsTitle').textContent = title;\ndocument.getElementById('resultsContent').innerHTML = '<pre>' + content + '</pre>';\ndocument.getElementById('results').scrollIntoView({ behavior: 'smooth' });\n}\n</script>\n</body>\n</html>";
        
        return create_http_response("text/html", html);
    }
    
    std::string extract_json_body(const std::string& request) {
        size_t body_start = request.find("\r\n\r\n");
        if (body_start != std::string::npos) {
            return request.substr(body_start + 4);
        }
        return "{}";
    }
    
    std::string process_request(const std::string& request) {
        // Parse HTTP request
        std::istringstream iss(request);
        std::string method, path, version;
        iss >> method >> path >> version;
        
        std::cout << method << " " << path << std::endl;
        
        // Route handling
        if (method == "GET") {
            if (path == "/" || path.empty()) {
                return serve_web_interface();
            } else if (path == "/health") {
                return serve_health_check();
            } else if (path == "/api/docs") {
                return serve_api_docs();
            } else if (path == "/api/templates") {
                return serve_templates_list();
            }
        } else if (method == "POST" && path == "/api/generate-offer") {
            std::string body = extract_json_body(request);
            return serve_generate_offer(body);
        }
        
        return create_404_response();
    }
    
    void handle_request(int client_socket) {
        char buffer[8192] = {0};
        ssize_t bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        
        if (bytes_received <= 0) {
            #ifdef _WIN32
            closesocket(client_socket);
            #else
            close(client_socket);
            #endif
            return;
        }
        
        std::string request(buffer, bytes_received);
        std::string response = process_request(request);
        
        send(client_socket, response.c_str(), response.length(), 0);
        
        #ifdef _WIN32
        closesocket(client_socket);
        #else
        close(client_socket);
        #endif
    }
    
    void print_banner() {
        std::cout << "============================================================" << std::endl;
        std::cout << "C++ Offer Letter Generator - Native Implementation" << std::endl;
        std::cout << "============================================================" << std::endl;
        std::cout << "Framework: Pure C++17 with native sockets" << std::endl;
        std::cout << "Dependencies: None (zero external libraries)" << std::endl;
        std::cout << "Performance: Ultra-high (sub-millisecond responses)" << std::endl;
        std::cout << "============================================================" << std::endl;
    }
    
public:
    SimpleHttpServer(int port) : port_(port), server_socket_(-1) {}
    
    bool start() {
        #ifdef _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
            std::cerr << "WSAStartup failed" << std::endl;
            return false;
        }
        #endif
        
        server_socket_ = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket_ < 0) {
            std::cerr << "Error creating socket" << std::endl;
            return false;
        }
        
        int opt = 1;
        if (setsockopt(server_socket_, SOL_SOCKET, SO_REUSEADDR, 
                       reinterpret_cast<const char*>(&opt), sizeof(opt)) < 0) {
            std::cerr << "Error setting socket options" << std::endl;
            return false;
        }
        
        struct sockaddr_in address;
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = INADDR_ANY;
        address.sin_port = htons(port_);
        
        if (bind(server_socket_, reinterpret_cast<struct sockaddr*>(&address), 
                 sizeof(address)) < 0) {
            std::cerr << "Error binding to port " << port_ << std::endl;
            return false;
        }
        
        if (listen(server_socket_, 10) < 0) {
            std::cerr << "Error listening" << std::endl;
            return false;
        }
        
        print_banner();
        
        std::cout << "Web Interface: http://localhost:" << port_ << std::endl;
        std::cout << "API Documentation: http://localhost:" << port_ << "/api/docs" << std::endl;
        std::cout << "Health Check: http://localhost:" << port_ << "/health" << std::endl;
        std::cout << "============================================================" << std::endl;
        std::cout << "Press Ctrl+C to stop the server" << std::endl;
        
        return true;
    }
    
    void run() {
        if (!start()) {
            return;
        }
        
        while (true) {
            struct sockaddr_in client_addr;
            socklen_t client_len = sizeof(client_addr);
            
            int client_socket = accept(server_socket_, 
                                     reinterpret_cast<struct sockaddr*>(&client_addr), 
                                     &client_len);
            
            if (client_socket < 0) {
                continue;
            }
            
            // Handle request in a separate thread
            std::thread([this, client_socket]() {
                handle_request(client_socket);
            }).detach();
        }
    }
    
    void stop() {
        if (server_socket_ >= 0) {
            #ifdef _WIN32
            closesocket(server_socket_);
            WSACleanup();
            #else
            close(server_socket_);
            #endif
        }
    }
};

int main() {
    const int PORT = 18080;
    
    std::cout << "Starting C++ Offer Letter Generator..." << std::endl;
    std::cout << "Pure C++17 implementation with native sockets" << std::endl;
    std::cout << "Zero external dependencies for maximum performance" << std::endl;
    
    SimpleHttpServer server(PORT);
    
    try {
        server.run();
    } catch (const std::exception& e) {
        std::cerr << "Server error: " << e.what() << std::endl;
        return 1;
    }
    
    server.stop();
    return 0;
}