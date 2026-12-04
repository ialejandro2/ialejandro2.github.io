const mongoose = require('mongoose');
const Trip = require('../models/travlr');
const Model = mongoose.model('trips');

// GET: /trips - lists all the trips
// Regardless of outcome, response must include HTML status code
// and JSON message to the requesting client

const tripsList = async (req, res) => {
    try {
        const trips = await Model.find({}).exec();

        return res.status(200).json(trips);
    } catch (err) {
        console.error('Error retrieving trips:', err);

        return res.status(500).json({
            message: 'Unable to retrieve trips'
        });
    }
};


// GET: /trips/:tripCode - lists a single trip
// Regardless of outcome, response must include HTML status code
// and JSON message to the requesting client

const tripsFindByCode = async (req, res) => {
    try {
        const tripCode = req.params.tripCode;

        if (!tripCode || !tripCode.trim()) {
            return res.status(400).json({
                message: 'Trip code is required'
            });
        }

        const trip = await Model.findOne({
            code: tripCode
        }).exec();

        if (!trip) {
            return res.status(404).json({
                message: 'Trip not found'
            });
        }

        return res.status(200).json(trip);

    } catch (err) {
        console.error('Error retrieving trip:', err);

        return res.status(500).json({
            message: 'Unable to retrieve trip'
        });
    }
};


// POST: /trips - Adds a new Trip
// Regardless of outcome, response must include HTML status code
// and JSON message to the requesting client

const tripsAddTrip = async (req, res) => {
    try {
        const requiredFields = [
            'code', 'name', 'length', 'start',
            'resort', 'perPerson', 'image', 'description'
        ];

        const missingFields = requiredFields.filter(field => {
            const value = req.body?.[field];
            return value === undefined ||
                value === null ||
                (typeof value === 'string' && !value.trim());
        });

        if (missingFields.length > 0) {
            return res.status(400).json({
                message: 'Missing required trip fields',
                fields: missingFields
            });
        }

        const price = Number(req.body.perPerson);

        if (!Number.isFinite(price) || price < 0) {
            return res.status(400).json({
                message: 'Price per person must be a valid non-negative number'
            });
        }

        const newTrip = new Model({
            code: req.body.code,
            name: req.body.name,
            length: req.body.length,
            start: req.body.start,
            resort: req.body.resort,
            perPerson: price,
            image: req.body.image,
            description: req.body.description
        });

        const existingTrip = await Model.findOne({
            code: req.body.code
        }).exec();

        if (existingTrip) {
            return res.status(409).json({
                message: 'A trip with this code already exists'
        });
}

        const savedTrip = await newTrip.save();

        return res.status(201).json(savedTrip);

    } catch (err) {
        if (err.code === 11000) {
            return res.status(409).json({
                message: 'A trip with this code already exists'
            });
        }

        if (err.name === 'ValidationError' ||
            err.name === 'CastError') {
            return res.status(400).json({
                message: 'Invalid trip data'
            });
        }

        console.error('Error creating trip:', err);

        return res.status(500).json({
            message: 'Unable to create trip'
        });
    }
};


// PUT: /trips/:tripCode - Updates an existing Trip
// Regardless of outcome, response must include HTML status code
// and JSON message to the requesting client

const tripsUpdateTrip = async (req, res) => {
    try {
        const tripCode = req.params.tripCode;

        if (!tripCode || !tripCode.trim()) {
            return res.status(400).json({
                message: 'Trip code is required'
            });
        }

        const allowedFields = [
            'code', 'name', 'length', 'start',
            'resort', 'perPerson', 'image', 'description'
        ];

        const updates = {};

        for (const field of allowedFields) {
            if (req.body?.[field] !== undefined) {
                const value = req.body[field];

                if (value === null ||
                    (typeof value === 'string' && !value.trim())) {
                    return res.status(400).json({
                        message: `Invalid value for ${field}`
                    });
                }

                updates[field] = value;
            }
        }

        if (Object.keys(updates).length === 0) {
            return res.status(400).json({
                message: 'No valid trip fields provided'
            });
        }

        if (updates.perPerson !== undefined) {
            const price = Number(updates.perPerson);

            if (!Number.isFinite(price) || price < 0) {
                return res.status(400).json({
                    message: 'Price per person must be a valid non-negative number'
                });
            }

            updates.perPerson = String(price);
        }

        if (updates.start !== undefined &&
            Number.isNaN(new Date(updates.start).getTime())) {
            return res.status(400).json({
                message: 'Invalid trip start date'
            });
        }

        if (updates.code !== undefined &&
            updates.code !== tripCode) {
            const duplicate = await Model.findOne({
                code: updates.code
            }).exec();

            if (duplicate) {
                return res.status(409).json({
                    message: 'A trip with this code already exists'
                });
            }
        }

        const updatedTrip = await Model.findOneAndUpdate(
            { code: tripCode },
            { $set: updates },
            {
                new: true,
                runValidators: true
            }
        ).exec();

        if (!updatedTrip) {
            return res.status(404).json({
                message: 'Trip not found'
            });
        }

        return res.status(200).json(updatedTrip);

    } catch (err) {
        if (err.code === 11000) {
            return res.status(409).json({
                message: 'A trip with this code already exists'
            });
        }

        if (err.name === 'ValidationError' ||
            err.name === 'CastError') {
            return res.status(400).json({
                message: 'Invalid trip data'
            });
        }

        console.error('Error updating trip:', err);

        return res.status(500).json({
            message: 'Unable to update trip'
        });
    }
};


module.exports = {
    tripsList,
    tripsFindByCode,
    tripsAddTrip,
    tripsUpdateTrip
};