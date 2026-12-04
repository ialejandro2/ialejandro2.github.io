var express = require('express');
var router = express.Router();

const ctrlMAin = require('../controllers/main');

/* GET home page. */
router.get('/', ctrlMAin.index);

module.exports = router;
