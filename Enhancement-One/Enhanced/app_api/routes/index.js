const express = require('express');
const router = express.Router();
const jwt = require('jsonwebtoken'); // Enable JSON Web Tokens

const tripsController = require('../controllers/trips');
const authController = require('../controllers/authentication');
const User = require('../models/user'); //Milestone 2: Import the User model

// Method to authenticate our JWT
function authenticateJWT(req, res, next) {
    // console.log('In Middleware');

    const authHeader = req.headers.authorization; //change to lowercase for consistency

if (!authHeader) {
    return res.status(401).json({
        message: 'Authentication token required'
    });
}

const parts = authHeader.split(' ');

if (parts.length !== 2 || parts[0] !== 'Bearer' || !parts[1]) {
    return res.status(401).json({
        message: 'Invalid authorization header format'
    });
}

const token = parts[1];

    // console.log(process.env.JWT_SECRET);
    // console.log(jwt.decode(token));
    jwt.verify(token, process.env.JWT_SECRET, (err, verified) => {
    if (err) {
        return res.status(401).json({
            message: 'Invalid or expired authentication token'
        });
    }

    req.auth = verified;
    next();
});
}

// Allow only administrators to access protected operations.
const authorizeAdmin = async (req, res, next) => {
    try {
        if (!req.auth || !req.auth._id) {
            return res.status(401).json({
                message: 'Authentication required'
            });
        }

        const user = await User.findById(req.auth._id);

        if (!user || user.role !== 'admin') {
            return res.status(403).json({
                message: 'Administrator access required'
            });
        }

        next();
    } catch (err) {
        return res.status(500).json({
            message: 'Authorization check failed'
        });
    }
};

router
    .route('/register')
    .post(authController.register);

// Define route for login endpoint
router
    .route('/login')
    .post(authController.login);

router
    .route('/trips')
    .get(tripsController.tripsList)
    .post(authenticateJWT, authorizeAdmin, tripsController.tripsAddTrip);

router
    .route('/trips/:tripCode')
    .get(tripsController.tripsFindByCode)
    .put(authenticateJWT, authorizeAdmin, tripsController.tripsUpdateTrip);
    
module.exports = router;