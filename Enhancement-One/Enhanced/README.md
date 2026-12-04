# CS 465 Full Stack Development

## Travlr Getaways

This repository contains my completed Travlr Getaways full stack web application for CS 465. Throughout this project, I developed both a customer-facing website and an administrative single-page application. The project uses the MEAN stack with MongoDB, Express, Angular, and Node.js. During development, I worked with frontend and backend development, databases, RESTful APIs, authentication, and testing.

## Architecture

### Compare and contrast the types of frontend development you used in your full stack project, including Express HTML, JavaScript, and the single-page application (SPA).

Throughout this project, I worked with different approaches to frontend development. The customer-facing Travlr website uses Express with Handlebars templates to generate pages on the server. We started with a static HTML website and later converted parts of it into templates so trip information could be displayed dynamically instead of being hardcoded into the HTML.

JavaScript was used throughout the project to add functionality and connect different parts of the application. For the administrative side, I used Angular to create a single-page application (SPA). The SPA was different from the customer-facing website because Angular uses components, services, and routing to update the interface without loading an entirely new webpage for every action. The administrative SPA allowed an authenticated administrator to view trips and add or edit trip information through the API.

### Why did the backend use a NoSQL MongoDB database?

MongoDB worked well for this project because the trip information could be stored as documents with fields such as the trip code, name, resort, length, price, image, and description. MongoDB also works well with JavaScript-based applications because its document structure is similar to JSON. Mongoose provided schemas and models that helped define how the application stored and retrieved the data. Using MongoDB also made it possible for both the customer-facing website and Angular application to work with the same trip data through the backend.

## Functionality

### How is JSON different from JavaScript and how does JSON tie together the frontend and backend development pieces?

JavaScript is a programming language that can contain variables, functions, logic, and other instructions. JSON is a data format used to represent and exchange information. In this project, JSON helped connect the frontend and backend because the RESTful API could return trip information from the database in a format that the frontend could easily process. This allowed data stored in MongoDB to travel through the Express API and be displayed by the application.

### Provide instances in the full stack process when you refactored code to improve functionality and efficiencies, and name the benefits that come from reusable UI components.

One major example of refactoring was converting the original static travel page into a Handlebars template. Instead of manually writing HTML for every trip, the application could retrieve trip information and dynamically generate the page. Later, the application was refactored again to retrieve this information from MongoDB instead of relying only on the original JSON data.

The Angular administrative application also demonstrated the benefits of reusable UI components. Trip cards could use the same component structure for multiple trips instead of creating separate code for each one. Components were also created for features such as the navigation bar, login page, adding trips, and editing trips. Reusable components reduce duplicate code, make the application easier to maintain, and allow changes to be made in one location instead of repeatedly throughout the application.

## Testing

### Explain your understanding of methods, endpoints, and security in a full stack application.

Testing was an important part of connecting the different layers of the application. RESTful API endpoints provide specific locations where the frontend can communicate with the backend. Different HTTP methods perform different operations. For example, GET requests retrieve trip information, POST requests can add new information, and PUT requests can update existing trip information. I tested the API during development to make sure requests returned the expected data and that changes were correctly stored in MongoDB.

Adding security made testing more complicated because some endpoints should not be available to every user. In the final part of the project, authentication was added using a login system and JSON Web Tokens (JWT). After a successful login, the application receives a token that can be included with requests to protected endpoints. The Angular application also changes what controls are displayed depending on whether the administrator is logged in. For example, the Add Trip and Edit Trip controls are only available to an authenticated user.

Testing secure endpoints therefore requires more than simply sending a request. The authentication process and token must also be considered. Testing should include successful requests from authenticated users as well as situations where authentication is missing or invalid. This project helped me understand that security affects the frontend, API, and backend instead of being limited to just creating a login page.

## Reflection

### How has this course helped you in reaching your professional goals? What skills have you learned, developed, or mastered in this course to help you become a more marketable candidate in your career field?

This course helped me better understand how the different areas of software development work together to create a complete application. Before working through this project, I had experience with programming, but this project gave me more experience connecting frontend development, backend development, APIs, databases, and authentication into one application.

I gained hands-on experience with technologies including Node.js, Express, Angular, MongoDB, Mongoose, Handlebars, RESTful APIs, JSON, and JWT authentication. I also became more comfortable working with the command line, testing APIs, debugging errors, organizing a larger project, and using Git and GitHub throughout the development process.

One of the most valuable things I learned was how data moves through a full stack application. I now have a better understanding of how a frontend sends a request, how an API processes that request, how the backend communicates with a database, and how the results are returned to the user. I also learned how authentication can be incorporated into that process to protect certain functionality.

My goal is to begin a career as a software developer, with a particular interest in backend development. This course gave me practical experience with many concepts that are relevant to that goal. Completing a full stack application also gives me a project that demonstrates my ability to work with multiple technologies and understand how the different layers of a modern web application interact.
